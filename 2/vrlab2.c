#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/file.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

int fib(int n) {
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);
}

int main (int argc, char *argv[]) {
    pid_t parent_pid, cpid;
    int status = 0;

    if (argc < 2) {
        fprintf(stderr, "Usage: ./lab2 n\n");
        return 1;
    }

    int n = atoi(argv[1]);
    if (n < 0) {
        fprintf(stderr, "n must be non-negative\n");
        return 1;
    }

    parent_pid = getpid();
    (void)parent_pid;

    cpid = fork();
    if (cpid < 0) {
        perror("fork");
        return 1;
    }

    if (cpid == 0) {
        int logfd = open("log", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (logfd == -1) {
            write(2, "open log failed\n", 16);
            _exit(2);
        }

        time_t now = time(NULL);
        struct tm tm;
        localtime_r(&now, &tm);

        char buf[256];
        size_t len;

        len = (size_t)strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S\n", &tm);
        if (len > 0) write(logfd, buf, len);

        int f = fib(n);
        int wlen = snprintf(buf, sizeof(buf), "fib %d = %d\n", n, f);
        if (wlen > 0) write(logfd, buf, (size_t)wlen);

        fsync(logfd);
        close(logfd);

        _exit((unsigned char)(n & 0xFF));
    } else {
        pid_t w = wait(&status);
        if (w < 0) {
            perror("wait");
            return 1;
        }

        if (WIFEXITED(status)) {
            int code = WEXITSTATUS(status);
            printf("my child (%d) exited with code: %d\n", (int)w, code);
        } else if (WIFSIGNALED(status)) {
            printf("my child (%d) terminated by signal: %d\n", (int)w, WTERMSIG(status));
        } else {
            printf("my child (%d) did not exit normally\n", (int)w);
        }
        return 0;
    }
}

