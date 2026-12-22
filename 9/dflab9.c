#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/syscall.h>
#include <time.h>

#define NPHIL 5
static int g_limit = 50;

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
#if defined(__linux__)
    struct seminfo *__buf;
#endif
};

typedef struct {
    int id;
    int first;
    int second;
} thread_arg_t;

static int g_semid = -1;
static union semun g_semun;

static int semWait(int semid, unsigned short semnum) {
    struct sembuf op = {0};
    op.sem_num = semnum;
    op.sem_op = -1;
    op.sem_flg = SEM_UNDO;
    return semop(semid, &op, 1);
}

static int semSignal(int semid, unsigned short semnum) {
    struct sembuf op = {0};
    op.sem_num = semnum;
    op.sem_op = +1;
    op.sem_flg = SEM_UNDO;
    return semop(semid, &op, 1);
}

static void tiny_pause(useconds_t us_min, useconds_t us_max) {
    if (us_max <= us_min) {
        usleep(us_min);
        return;
    }
    unsigned int r = (unsigned int)rand();
    useconds_t span = us_max - us_min;
    usleep(us_min + (r % (span + 1)));
}

static void *philosopher(void *vp) {
    thread_arg_t *arg = (thread_arg_t *)vp;
    pid_t pid = getpid();
    pid_t tid = (pid_t)syscall(SYS_gettid);

    printf("Philosopher %d thread pid: %d tid: %d\n", arg->id, (int)pid, (int)tid);
    fflush(stdout);

    for (int k = 0; k < g_limit; ++k) {
        printf("Philosopher %d is thinking...\n", arg->id);
        fflush(stdout);
        tiny_pause(10000, 150000);

        printf("Philosopher %d is hungry...\n", arg->id);
        fflush(stdout);

        if (semWait(g_semid, (unsigned short)arg->first) == -1) break;
        if (semWait(g_semid, (unsigned short)arg->second) == -1) {
            semSignal(g_semid, (unsigned short)arg->first);
            break;
        }

        printf("Philosopher %d is eating.\n", arg->id);
        fflush(stdout);
        tiny_pause(5000, 80000);

        semSignal(g_semid, (unsigned short)arg->second);
        semSignal(g_semid, (unsigned short)arg->first);

        printf("Philosopher %d has put down both forks.\n", arg->id);
        fflush(stdout);
    }

    printf("Philosopher %d has finished\n", arg->id);
    fflush(stdout);
    return NULL;
}

int main(int argc, char **argv) {
    if (argc > 1) g_limit = atoi(argv[1]);
    if (g_limit < 0) g_limit = 0;
    printf("Limit set to %d\n", g_limit);

    key_t key = ftok(".", 'G');
    if (key == (key_t)-1) return 1;

    g_semid = semget(key, NPHIL, IPC_CREAT | IPC_EXCL | 0666);
    if (g_semid == -1) {
        if (errno == EEXIST)
            g_semid = semget(key, NPHIL, 0666);
    }
    if (g_semid == -1) return 1;

    printf("Created semaphore with ID: %d\n", g_semid);

    unsigned short initvals[NPHIL];
    for (int i = 0; i < NPHIL; ++i) initvals[i] = 1;
    g_semun.array = initvals;
    if (semctl(g_semid, 0, SETALL, g_semun) == -1) return 1;

    printf("Initializing variables....\n");

    thread_arg_t targs[NPHIL];
    for (int i = 0; i < NPHIL; ++i) {
        targs[i].id = i;
        if (i == 4) {
            targs[i].first = 0;
            targs[i].second = 4;
        } else {
            targs[i].first = i;
            targs[i].second = (i + 1) % NPHIL;
        }
        printf("Philospher %d will pick up fork %d, then fork %d\n",
               i, targs[i].first, targs[i].second);
    }

    pthread_t tids[NPHIL];
    srand((unsigned int)(time(NULL) ^ getpid()));
    for (int i = 0; i < NPHIL; ++i) {
        printf("Spawning thread for philosopher %d\n", i);
        fflush(stdout);
        pthread_create(&tids[i], NULL, philosopher, &targs[i]);
    }

    for (int i = 0; i < NPHIL; ++i) {
        printf("Calling pthread_join for Philosopher %d...\n", i);
        fflush(stdout);
        pthread_join(tids[i], NULL);
    }

    printf("Deleting semaphores with ID: %d\n", g_semid);
    semctl(g_semid, 0, IPC_RMID);

    return 0;
}

