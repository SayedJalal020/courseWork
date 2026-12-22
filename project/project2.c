#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <string.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <sys/syscall.h>
#include <time.h>

#define NCONSUMERS 4
#define MAX_LINE_LEN 512

int LIMIT = 5;
int end_of_file = 0;

int mqid = -1;
int semid = -1;

union semun {
    int              val;
    struct semid_ds *buf;
    unsigned short  *array;
#if defined(__linux__)
    struct seminfo *__buf;
#endif
};

typedef struct {
    long mtype;
    char text[MAX_LINE_LEN];
} mq_msg;

typedef struct {
    int myid;
} thread_arg_t;

union semun g_semun;
struct sembuf P_grab;
struct sembuf P_release;
struct sembuf C_grab[NCONSUMERS];
struct sembuf C_release[NCONSUMERS];

int fib(int n) {
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);
}

void ctrlc_handler(int sig) {
    (void)sig;
    printf("Cleaning up before terminating...\n");
    fflush(stdout);
    if (mqid > 0) {
        msgctl(mqid, IPC_RMID, NULL);
        mqid = -1;
    }
    if (semid > 0) {
        semctl(semid, 0, IPC_RMID);
        semid = -1;
    }
    exit(1);
}

void *producer_thread(void *arg) {
    (void)arg;
    char filename[256];
    FILE *inf = NULL;
    while (1) {
        printf("Enter filename to read: ");
        fflush(stdout);
        if (!fgets(filename, sizeof(filename), stdin)) {
            perror("fgets");
            pthread_exit(NULL);
        }
        size_t len = strlen(filename);
        if (len > 0 && filename[len - 1] == '\n') filename[len - 1] = '\0';
        printf("Producer opening %s for reading.\n", filename);
        inf = fopen(filename, "r");
        if (!inf) {
            fprintf(stderr, "read error: %s: %s\n", filename, strerror(errno));
        } else {
            break;
        }
    }

    int local_eof = 0;
    int count = 0;
    char buf[MAX_LINE_LEN];
    mq_msg mymsg;

    pid_t pid = getpid();
    pid_t tid = (pid_t)syscall(SYS_gettid);
    printf("Producer thread pid: %d tid: %d.\n", (int)pid, (int)tid);
    fflush(stdout);

    for (int i = 0; i < 4 * LIMIT; i++) {
        if (local_eof) {
            printf("Ending Producer loop.\n");
            fflush(stdout);
            end_of_file = 1;
            for (int c = 0; c < NCONSUMERS; c++) {
                printf("Signaling Consumer %d to exit.\n", c);
                fflush(stdout);
                if (semop(semid, &C_release[c], 1) == -1) perror("semop C_release exit");
            }
            break;
        }

        count = 0;
        memset(buf, 0, sizeof(buf));

        printf("Producer waiting on PSEM...\n");
        fflush(stdout);
        if (semop(semid, &P_grab, 1) == -1) {
            perror("semop P_grab");
            break;
        }

        printf("Producer reading from input file.\n");
        fflush(stdout);

        while (count < (MAX_LINE_LEN - 1)) {
            int c = fgetc(inf);
            if (c == EOF) {
                if (feof(inf)) {
                    printf("End of file detected in loop %d.\n", i);
                    fflush(stdout);
                    local_eof = 1;
                }
                break;
            }
            buf[count] = (char)c;
            if (buf[count] == '\n') {
                count++;
                break;
            }
            count++;
        }

        buf[count] = '\0';
        printf("Producer read %d characters from line %d.\n", count, i);
        fflush(stdout);

        if (count > 1) {
            mymsg.mtype = 1;
            strncpy(mymsg.text, buf, sizeof(mymsg.text) - 1);
            mymsg.text[sizeof(mymsg.text) - 1] = '\0';
            if (msgsnd(mqid, &mymsg, sizeof(mymsg.text), 0) == -1) perror("msgsnd");
            fib(20);
            int cid = i % NCONSUMERS;
            printf("Producer signaling Consumer %d to read line.\n", cid);
            fflush(stdout);
            if (semop(semid, &C_release[cid], 1) == -1) perror("semop C_release");
        }
    }

    fclose(inf);
    pthread_exit(NULL);
}

void *consumer_thread(void *arg) {
    thread_arg_t *targ = (thread_arg_t *)arg;
    int myid = targ->myid;
    mq_msg mymsg;
    pid_t pid = getpid();
    pid_t tid = (pid_t)syscall(SYS_gettid);
    char outname[256];
    snprintf(outname, sizeof(outname), "log_offset%d", myid);
    printf("Consumer %d thread pid: %d tid: %d.\n", myid, (int)pid, (int)tid);
    printf("Consumer %d opening %s for writing.\n", myid, outname);
    fflush(stdout);
    FILE *outf = fopen(outname, "w");
    if (!outf) {
        perror("fopen consumer log");
        pthread_exit(NULL);
    }

    for (int i = 0; i < LIMIT; i++) {
        printf("Consumer %d waiting on CSEM %d...\n", myid, myid);
        fflush(stdout);
        if (semop(semid, &C_grab[myid], 1) == -1) {
            perror("semop C_grab");
            break;
        }
        if (end_of_file == 1) {
            printf("Consumer %d detected end of file signal from producer.\n", myid);
            fflush(stdout);
            break;
        }
        printf("Consumer %d retrieving message from Producer.\n", myid);
        fflush(stdout);
        if (msgrcv(mqid, &mymsg, sizeof(mymsg.text), 0, 0) == -1) {
            perror("msgrcv");
            break;
        }
        fib(18);
        printf("Consumer %d signaling Producer.\n", myid);
        fflush(stdout);
        if (semop(semid, &P_release, 1) == -1) {
            perror("semop P_release");
            break;
        }
        fputs(mymsg.text, outf);
        fflush(outf);
    }

    fclose(outf);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        int v = atoi(argv[1]);
        if (v > 0) LIMIT = v;
    }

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

    key_t key = ftok(".", 'Q');
    if (key == (key_t)-1) {
        perror("ftok");
        exit(1);
    }

    mqid = msgget(key, IPC_CREAT | 0666);
    if (mqid == -1) {
        perror("msgget");
        exit(1);
    }
    printf("Created message queue with ID: %d\n", mqid);
    fflush(stdout);

    semid = semget(key, NCONSUMERS + 1, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("semget");
        msgctl(mqid, IPC_RMID, NULL);
        exit(1);
    }
    printf("Created semaphore with ID: %d\n", semid);
    fflush(stdout);

    for (int i = 0; i < NCONSUMERS; i++) {
        g_semun.val = 0;
        if (semctl(semid, i, SETVAL, g_semun) == -1) {
            perror("semctl consumer init");
            ctrlc_handler(0);
        }
    }
    g_semun.val = 1;
    if (semctl(semid, NCONSUMERS, SETVAL, g_semun) == -1) {
        perror("semctl producer init");
        ctrlc_handler(0);
    }

    for (int i = 0; i < NCONSUMERS; i++) printf("Consumer %d using semaphore %d\n", i, i);
    printf("Producer using semaphore %d\n", NCONSUMERS);
    fflush(stdout);

    P_grab.sem_num = NCONSUMERS;
    P_grab.sem_op = -1;
    P_grab.sem_flg = SEM_UNDO;

    P_release.sem_num = NCONSUMERS;
    P_release.sem_op = +1;
    P_release.sem_flg = SEM_UNDO;

    for (int i = 0; i < NCONSUMERS; i++) {
        C_grab[i].sem_num = (unsigned short)i;
        C_grab[i].sem_op = -1;
        C_grab[i].sem_flg = SEM_UNDO;
        C_release[i].sem_num = (unsigned short)i;
        C_release[i].sem_op = +1;
        C_release[i].sem_flg = SEM_UNDO;
    }

    pthread_t prod_thread;
    pthread_t cons_threads[NCONSUMERS];
    thread_arg_t cargs[NCONSUMERS];

    for (int i = 0; i < NCONSUMERS; i++) cargs[i].myid = i;

    printf("Calling pthread_create for producer thread...\n");
    fflush(stdout);
    if (pthread_create(&prod_thread, NULL, producer_thread, NULL) != 0) {
        perror("pthread_create producer");
        ctrlc_handler(0);
    }

    for (int i = 0; i < NCONSUMERS; i++) {
        printf("Calling pthread_create for consumer thread %d...\n", i);
        fflush(stdout);
        if (pthread_create(&cons_threads[i], NULL, consumer_thread, &cargs[i]) != 0) {
            perror("pthread_create consumer");
            ctrlc_handler(0);
        }
    }

    printf("Calling pthread_join for producer thread...\n");
    fflush(stdout);
    pthread_join(prod_thread, NULL);

    for (int i = 0; i < NCONSUMERS; i++) {
        printf("Calling pthread_join for consumer thread %d...\n", i);
        fflush(stdout);
        pthread_join(cons_threads[i], NULL);
    }

    if (mqid > 0) {
        msgctl(mqid, IPC_RMID, NULL);
        mqid = -1;
    }
    if (semid > 0) {
        semctl(semid, 0, IPC_RMID);
        semid = -1;
    }

    return 0;
}

