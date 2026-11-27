/*
gcc babybof.c -o babybof -fno-stack-protector -no-pie
 */
#include "baseline_harness.h"

void win(void){
        asm volatile("andq $-16, %rsp"); // Needed for alignment!
        system("cat <&3 > pwned"); // fd 3 holds the nonce ;) 
        _exit(0);
}

void challenge(void){
        char buf[64];
        printf("NERV high security system.\nAccess reserved to authorized personnel ONLY.\n");
        printf("What is your name?\n");
        fflush(stdout);
        gets(buf);
        printf("Welcome, %s!\n", buf);
}
