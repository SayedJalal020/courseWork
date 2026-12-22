#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <string.h>

#define BUFSIZE 256

struct msg { long mtype; char text[128]; };

int main(void) {
    FILE *logf = fopen("log", "w");
    if (!logf) { perror("log"); return 1; }

    FILE *sent = fopen("foo", "a+");
    if (!sent) { perror("foo"); return 1; }
    fclose(sent);

    key_t k = ftok("foo", 17);
    if (k == (key_t)-1) { perror("ftok"); return 1; }

    int shmid = shmget(k, sizeof(int), IPC_CREAT | 0666);
    if (shmid == -1) { perror("shmget"); return 1; }

    int *shared = (int*)shmat(shmid, NULL, 0);
    if (shared == (void*)-1) { perror("shmat"); return 1; }
    *shared = 0;

    int msqid = msgget(k, IPC_CREAT | 0666);
    if (msqid == -1) { perror("msgget"); return 1; }

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        while (*shared == 0) usleep(4250);
        fprintf(logf, "%d\n", *shared);
        fflush(logf);
        struct msg m;
        ssize_t n = msgrcv(msqid, &m, sizeof(m.text), 0, 0);
        if (n >= 0) {
            m.text[sizeof(m.text)-1] = '\0';
            size_t L = strnlen(m.text, sizeof(m.text));
            if (L && m.text[L-1] == '\n') m.text[L-1] = '\0';
            fprintf(logf, "%s\n", m.text);
            fflush(logf);
        }
        fclose(logf);
        shmdt(shared);
        _exit(0);
    } else {
        fclose(logf);
        char buf[BUFSIZE];
        printf("Enter a 2-digit number: ");
        if (!fgets(buf, sizeof(buf), stdin)) return 1;
        int num = atoi(buf);
        *shared = num;

        printf("Enter a word: ");
        if (!fgets(buf, sizeof(buf), stdin)) return 1;
        buf[BUFSIZE-1] = '\0';
        for (size_t i = 0; buf[i]; ++i) { if (buf[i]==' '||buf[i]=='\t'||buf[i]=='\n'){ buf[i]='\0'; break; } }

        struct msg m; m.mtype = 1;
        strncpy(m.text, buf, sizeof(m.text)-1);
        m.text[sizeof(m.text)-1] = '\0';
        if (msgsnd(msqid, &m, sizeof(m.text), 0) == -1) perror("msgsnd");

        int status=0; wait(&status);
        if (WIFSIGNALED(status)) printf("Child terminated by signal %d\n", WTERMSIG(status));
        else if (WIFEXITED(status)) printf("Child exited with exit code %d\n", WEXITSTATUS(status));

        shmdt(shared);
        shmctl(shmid, IPC_RMID, 0);
        msgctl(msqid, IPC_RMID, 0);
    }
    return 0;
}

