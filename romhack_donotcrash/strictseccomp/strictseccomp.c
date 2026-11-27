/*
gcc strictseccomp.c -o strictseccomp -fno-stack-protector -no-pie
 */
#include "strictseccomp_harness.h"
#include <fcntl.h>
#include <linux/seccomp.h>

static void install_filter(void){
        int fd = open("pwned", O_WRONLY | O_CREAT | O_TRUNC, 0644);   // File descriptor 4
        if (fd == -1) { perror("open pwned"); _exit(1); }
        if (prctl(PR_SET_SECCOMP, SECCOMP_MODE_STRICT, 0, 0, 0) == -1) {
                perror("PR_SET_SECCOMP");
                _exit(1);
        }
}

void challenge(void){
        static const char prompt[] = "What is your name?\n";
        char buf[64];
        write(1, prompt, sizeof prompt - 1);
        read(0, buf, 1024);
}
