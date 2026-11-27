/*
gcc rop_but_fast.c -o rop_but_fast -fno-stack-protector -no-pie
 */
#include "rop_but_fast_harness.h"

void challenge(void){
        char buf[64];
        printf("NERV high security system.\nAccess reserved to authorized personnel ONLY.\n");
        printf("What is your name?\n");
        fflush(stdout);
        gets(buf);
        printf("Welcome, %s!\n", buf);
}
