/*
gcc tinyseccomp.c -o tinyseccomp -fno-stack-protector -no-pie
 */
#include "baseline_harness.h"
#include <stddef.h>
#include <linux/audit.h>
#include <linux/filter.h>
#include <linux/seccomp.h>

#define BUF_SIZE 64

// Simulates a loaded .so in x86
extern void int80_gadget(void);
asm(
    ".globl int80_gadget\n"
    ".type  int80_gadget,@function\n"
    "int80_gadget:\n"
    "    int $0x80\n"
    "    ret\n"
);

static void install_filter(void){
    struct sock_filter filter[] = {
        BPF_STMT(BPF_LD  | BPF_W | BPF_ABS, offsetof(struct seccomp_data, arch)),
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, AUDIT_ARCH_X86_64, 0, 1),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_KILL_PROCESS),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW),
    };
    struct sock_fprog prog = {
        .len    = (unsigned short)(sizeof(filter) / sizeof(filter[0])),
        .filter = filter,
    };
    if (prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0) == -1) { perror("NO_NEW_PRIVS"); _exit(1); }
    if (prctl(PR_SET_SECCOMP, SECCOMP_MODE_FILTER, &prog, 0, 0) == -1) { perror("SECCOMP"); _exit(1); }
}

void challenge(void){
        static const char prompt[] = "What is your name?\n";
        char buf[BUF_SIZE];
        write(1, prompt, sizeof prompt - 1);
        read(0, buf, 1024);
        install_filter();
}
