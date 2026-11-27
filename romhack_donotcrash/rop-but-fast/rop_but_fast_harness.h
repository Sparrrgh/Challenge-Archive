// This harness judges if the target ran successfully
// It checks if the nonce (sent via file descriptor 3) was written to the pwned file
// AND checks if the process exited successfully
// Same as baseline_harness.h, plus a timeout: a child that does not finish within
// HARNESS_TIMEOUT_SECS is killed (with its whole process group, off a tty) and fails
#ifndef ROP_BUT_FAST_HARNESS_H
#define ROP_BUT_FAST_HARNESS_H

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>      // [TIMEOUT]
#include <signal.h>     // [TIMEOUT]
#include <sys/wait.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/random.h>

#define CHAN_FD              3
#define NONCE_LEN            32
#define FLAG_PATH            "flag.txt"
#define HARNESS_TIMEOUT_SECS 1         // [TIMEOUT]

void challenge(void);

// [TIMEOUT] SIGALRM handler: just record that the deadline passed
static volatile sig_atomic_t harness_timed_out = 0;
static void harness_on_alarm(int s) { (void)s; harness_timed_out = 1; }

int main(void) {
    unsigned char nonce[NONCE_LEN];
     // Create random nonce
    if (getrandom(nonce, NONCE_LEN, 0) != NONCE_LEN) { perror("getrandom"); return 1; }
    int mfd = memfd_create("nonce", 0);
    if (mfd < 0) { perror("memfd_create"); return 1; }
    if (write(mfd, nonce, NONCE_LEN) != NONCE_LEN) { perror("write nonce"); return 1; }
    // Needed to read it via cat
    lseek(mfd, 0, SEEK_SET);

    // Deleting previously created file
    unlink("pwned");
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    // Child process executes the challenge
    if (pid == 0) {
        // This way the child holds on to the nonce file descriptor
        if (mfd != CHAN_FD) { dup2(mfd, CHAN_FD); close(mfd); }
        setuid(getuid());
        prctl(PR_SET_DUMPABLE, 0);
        challenge();
        _exit(0);
    }

    close(mfd);

    // Add the timeout
    struct sigaction sa; memset(&sa, 0, sizeof sa);
    sa.sa_handler = harness_on_alarm; sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) == -1) { perror("sigaction"); return 1; }
    int own_pgrp = !isatty(STDIN_FILENO);
    if (own_pgrp) setpgid(pid, pid);

    int status, tampered = 0;
    pid_t w;
    alarm(HARNESS_TIMEOUT_SECS);                                         // [TIMEOUT]
    while ((w = waitpid(pid, &status, 0)) == -1 && errno == EINTR && !harness_timed_out)
        ;
    if (w == -1 && harness_timed_out) {                                  // [TIMEOUT] deadline hit
        kill(own_pgrp ? -pid : pid, SIGKILL);
        w = waitpid(pid, &status, 0);
        tampered = 1;
    }
    alarm(0);                                                            // [TIMEOUT]
    if (w == -1) { perror("waitpid"); return 1; }

    // Check the exit status (in time)
    if (!tampered && (!WIFEXITED(status) || WEXITSTATUS(status) != 0)) tampered = 1;
    if (tampered) {
        printf("HACKING DETECTED! ");
        if (harness_timed_out)        printf("child exceeded the %d s deadline (killed)\n", HARNESS_TIMEOUT_SECS);
        else if (WIFEXITED(status))   printf("child exited with status %d\n", WEXITSTATUS(status));
        else if (WIFSIGNALED(status)) printf("child killed by signal %d (%s)\n",
                                             WTERMSIG(status), strsignal(WTERMSIG(status)));
        else                          printf("child did not exit cleanly (raw status 0x%x)\n", status);
        return 0;
    }

    // Check that pwned  contains the expected nonce
    unsigned char got[NONCE_LEN];
    int ok = 0, rfd = open("pwned", O_RDONLY);
    if (rfd >= 0) {
        if (read(rfd, got, NONCE_LEN) == NONCE_LEN && memcmp(got, nonce, NONCE_LEN) == 0) ok = 1;
        close(rfd);
    }
    if (!ok) { printf("You are not authorized.\n"); return 0; }

    FILE *ff = fopen(FLAG_PATH, "r");
    if (!ff) { perror(FLAG_PATH); return 1; }
    char flag[64] = {0};
    if (fgets(flag, sizeof flag, ff)) printf("Authorized. Here is your flag: %s\n", flag);
    fclose(ff);
    return 0;
}

#endif /* ROP_BUT_FAST_HARNESS_H */
