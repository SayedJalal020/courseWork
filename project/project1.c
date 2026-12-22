#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_CMD_LEN 64
#define MAX_STR_LEN 512   

int pipefd[2];           
pid_t parent_pid = -1;
pid_t child_pid  = -1;
char **g_envp = NULL;

void ctrlc_handler(int sig) {
    (void)sig;
    pid_t me = getpid();

    if (me == parent_pid) {
        /* Parent */
        printf(" Parent process exiting.\n");
        fflush(stdout);
        if (pipefd[1] >= 0) {
            close(pipefd[1]);
            pipefd[1] = -1;
        }
        exit(1);
    } else {
        /* Child */
        printf("Child process exiting...\n");
        fflush(stdout);
        if (pipefd[0] >= 0) {
            close(pipefd[0]);
            pipefd[0] = -1;
        }
        _exit(1);
    }
}

static void strip_newline(char *buf, size_t maxlen) {
    size_t i = 0;
    while (buf[i] != '\0' && i < maxlen) {
        if (buf[i] == '\n') {
            buf[i] = '\0';
            break;
        }
        i++;
    }
}

int main(int argc, char *argv[], char *envp[]) {
    (void)argc;
    (void)argv;
    g_envp = envp;
    parent_pid = getpid();
  
    sigset_t set;
    sigfillset(&set);
    sigdelset(&set, SIGINT);
    if (sigprocmask(SIG_SETMASK, &set, NULL) == -1) {
        perror("sigprocmask");
        exit(1);
    }

    struct sigaction sa;
    sa.sa_handler = ctrlc_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;   
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }

    printf("Parent PID is %d\n", (int)parent_pid);
    fflush(stdout);

    while (1) {
        if (pipe(pipefd) == -1) {
            perror("pipe");
            exit(1);
        }

        child_pid = fork();
        if (child_pid < 0) {
            perror("fork");
            close(pipefd[0]);
            close(pipefd[1]);
            continue;
        }

        if (child_pid == 0) {
            if (pipefd[1] >= 0) {
                close(pipefd[1]);
                pipefd[1] = -1;
            }

            char cmd_buf[MAX_CMD_LEN] = {0};
            ssize_t n = read(pipefd[0], cmd_buf, sizeof(cmd_buf) - 1);
            if (n <= 0) {
                if (n < 0) perror("read");
                if (pipefd[0] >= 0) close(pipefd[0]);
                _exit(1);
            }
            cmd_buf[sizeof(cmd_buf) - 1] = '\0';

            printf("Received command '%s'\n", cmd_buf);
            fflush(stdout);

            if (strcmp(cmd_buf, "quit") == 0) {
                printf("Child sending special exit code to parent.\n");
                fflush(stdout);
                if (pipefd[0] >= 0) close(pipefd[0]);
                _exit(10);  
            } else if (strcmp(cmd_buf, "list") == 0) {
                if (pipefd[0] >= 0) close(pipefd[0]);
                char *args[] = { "/bin/ls", "ls", "-al", NULL };
                args[0] = "/bin/ls";
                args[1] = "-al";
                args[2] = NULL;
                execve("/bin/ls", &args[1], g_envp); 
                perror("execve");
                _exit(1);
            } else if (strcmp(cmd_buf, "cat") == 0) {
                char fname[256];
                printf("Enter filename: ");
                fflush(stdout);
                if (!fgets(fname, sizeof(fname), stdin)) {
                    perror("fgets");
                    if (pipefd[0] >= 0) close(pipefd[0]);
                    _exit(1);
                }
                strip_newline(fname, sizeof(fname));
                printf("Echoing contents of '%s'\n", fname);
                fflush(stdout);

                if (pipefd[0] >= 0) close(pipefd[0]);

                char *args[] = { "cat", fname, NULL };
                execve("/bin/cat", args, g_envp);
                perror("execve");
                _exit(1);
            } else if (strcmp(cmd_buf, "echo") == 0) {
                char echobuf[MAX_STR_LEN];
                printf("Enter string: ");
                fflush(stdout);
                if (!fgets(echobuf, sizeof(echobuf), stdin)) {
                    perror("fgets");
                    if (pipefd[0] >= 0) close(pipefd[0]);
                    _exit(1);
                }
                strip_newline(echobuf, sizeof(echobuf));
                printf("%s\n", echobuf);
                fflush(stdout);
                if (pipefd[0] >= 0) close(pipefd[0]);
                _exit(1);   
            } else {
                printf("Unrecognized command.\n");
                fflush(stdout);
                if (pipefd[0] >= 0) close(pipefd[0]);
                _exit(1);
            }
        } else {
            printf("Child PID is %d\n", (int)child_pid);
            fflush(stdout);

            if (pipefd[0] >= 0) {
                close(pipefd[0]);
                pipefd[0] = -1;
            }

            char cmd_buf[MAX_CMD_LEN];
            memset(cmd_buf, 0, sizeof(cmd_buf));

            printf("Enter command: ");
            fflush(stdout);

            if (!fgets(cmd_buf, sizeof(cmd_buf), stdin)) {
                printf("\nEOF on stdin, exiting.\n");
                fflush(stdout);
                if (pipefd[1] >= 0) close(pipefd[1]);
                break;
            }
            strip_newline(cmd_buf, sizeof(cmd_buf));

            size_t len = strlen(cmd_buf) + 1;  
            if (write(pipefd[1], cmd_buf, len) < 0) {
                perror("write");
            }

            int status = 0;
            pid_t w = waitpid(child_pid, &status, 0);
            if (w < 0) {
                printf("waitpid() failed: %s\n", strerror(errno));
                fflush(stdout);
            } else {
                int exit_code = 0;
                if (WIFEXITED(status)) {
                    exit_code = WEXITSTATUS(status);
                    printf("Child exited with exit code %d\n", exit_code);
                } else if (WIFSIGNALED(status)) {
                    printf("Child exited due to signal: %d\n", WTERMSIG(status));
                } else {
                    printf("Child exited (status: 0x%x)\n", status);
                }
                fflush(stdout);

                if (pipefd[1] >= 0) {
                    close(pipefd[1]);
                    pipefd[1] = -1;
                }

                if (exit_code == 10) {
                    printf("Parent exiting.\n");
                    fflush(stdout);
                    break;
                }
            }
        }
    }

    return 0;
}

