#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/file.h>
#include <fcntl.h>

static int logfd = -1;

void usr1_handler(int sig) {
    (void)sig;
    const char msg[] = " (got the signal) ";
    if (logfd >= 0) write(logfd, msg, sizeof(msg) - 1);
}

int main(void) {
    sigset_t mask;
    sigfillset(&mask);
    sigprocmask(SIG_BLOCK, &mask, NULL);

    struct sigaction sa;
    sa.sa_handler = usr1_handler;
    sa.sa_flags = 0;
    sigfillset(&sa.sa_mask);
    sigaction(SIGUSR1, &sa, NULL);

    pid_t cpid = fork();
    if (cpid < 0) {
        perror("fork");
        exit(1);
    } else if (cpid == 0) {
        logfd = open("vrlab3.log", O_CREAT | O_WRONLY | O_TRUNC, 0644);
        write(logfd, "Go CSUB", 7);

        sigset_t unblk;
        sigfillset(&unblk);
        sigdelset(&unblk, SIGUSR1);
        sigsuspend(&unblk);

        write(logfd, " Roadrunners!", 13);
        close(logfd);
        _exit(0);
    } else {
        kill(cpid, SIGTERM);
        kill(cpid, SIGUSR1);

        int status;
        wait(&status);
        if (WIFSIGNALED(status))
            printf("child terminated by signal %d\n", WTERMSIG(status));
        else if (WIFEXITED(status))
            printf("child terminated with code %d.\n", WEXITSTATUS(status));

        int fd = open("vrlab3.log", O_RDONLY);
        if (fd >= 0) {
            char buf[256];
            ssize_t n = read(fd, buf, sizeof buf - 1);
            if (n > 0) {
                buf[n] = '\0';
                puts(buf);
            }
            close(fd);
        }
    }
    return 0;
}

