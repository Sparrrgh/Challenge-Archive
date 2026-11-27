/*
gcc must_go_on.c -o must_go_on -no-pie -fstack-protector-all
 */
#include "baseline_harness.h"
typedef void (*greet_fn)(void);

#define FIFTH 0x52616d69656cUL

struct greeter {
        char        buf[512];
        const char *prefix;
        long        angel;
        greet_fn    say;
};


static void spotted(void){
        printf("An angel appeared!!\n");
}

static struct greeter make_greeter(void){
        struct greeter g;
        g.prefix = "Welcome, ";
        g.angel  = FIFTH;
        g.say    = spotted;

        printf("NERV high security system.\nAccess reserved to authorized personnel ONLY.\n");
        printf("What is your name?\n");
        fflush(stdout);

        gets(g.buf);

        fputs(g.prefix, stdout);
        printf("%s!\n", g.buf);
        return g;
}

void challenge(void){
        struct greeter g = make_greeter();
        if (g.angel == FIFTH) {
                g.say();
        }
}
