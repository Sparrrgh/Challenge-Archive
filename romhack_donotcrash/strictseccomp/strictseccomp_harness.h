// This harness judges if the target ran successfully
// It checks if the nonce (sent via file descriptor 3) was written to the pwned file
// AND checks if the process exited successfully
// Same as baseline_harness.h, plus a setup step: before challenge() the child runs
// install_filter() (defined by the challenge), which opens "pwned" (-> fd 4) and then
// enters SECCOMP_MODE_STRICT, where open() is forbidden -- so the proof fd is handed out
#ifndef STRICTSECCOMP_HARNESS_H
#define STRICTSECCOMP_HARNESS_H

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/random.h>

#define CHAN_FD   3
#define NONCE_LEN 32
#define FLAG_PATH "flag.txt"

void challenge(void);
static void install_filter(void);   // [SETUP] defined by the challenge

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
        install_filter();   // [SETUP] open "pwned" (fd 4), then enter STRICT seccomp
        challenge();
        _exit(0);
    }

    close(mfd);

    int status;
    if (waitpid(pid, &status, 0) == -1) { perror("waitpid"); return 1; }

    // Check the exit status
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        printf("HACKING DETECTED! ");
        if (WIFEXITED(status))        printf("child exited with status %d\n", WEXITSTATUS(status));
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

#endif /* STRICTSECCOMP_HARNESS_H */
