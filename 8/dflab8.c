#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/syscall.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BLOCK_SIZE 8   
#define PSEM 0         
#define CSEM 1         

int limit = 50;        

char buffer[BLOCK_SIZE];
int count = 0;
int semid = -1;


union semun {
    int              val;
    struct semid_ds *buf;
    unsigned short  *array;
    struct seminfo  *__buf;
};


struct sembuf P_grab, P_release;
struct sembuf C_grab, C_release;


int fib(int n) {
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);
}

void* producer(void* arg) {
    (void)arg;
    pid_t tid = syscall(SYS_gettid);
    printf("Producer thread pid: %d tid: %d\n", getpid(), tid);

    FILE *in = fopen("poem", "r");
    if (!in) { perror("poem"); pthread_exit((void*)1); }

    for (int i = 0; i < limit; i++) {
        if (semop(semid, &P_grab, 1) == -1) { perror("P grab"); break; }

        count = 0;
        for (; count < BLOCK_SIZE; count++) {
            int c = fgetc(in);
            if (c == EOF) break;
            buffer[count] = (char)c;
        }

        fib(40);

        if (semop(semid, &C_release, 1) == -1) { perror("C release"); break; }
    }

    fclose(in);
    pthread_exit(0);
}


void* consumer(void* arg) {
    (void)arg;
    pid_t tid = syscall(SYS_gettid);
    printf("Consumer thread pid: %d tid: %d\n", getpid(), tid);

    FILE *out = fopen("log", "w");
    if (!out) { perror("log"); pthread_exit((void*)1); }

    for (int i = 0; i < limit; i++) {
        if (semop(semid, &C_grab, 1) == -1) { perror("C grab"); break; }

        if (count > 0) {
            fwrite(buffer, 1, count, out);
            memset(buffer, 0, count);
        }
        count = 0;

        fib(30);

        if (semop(semid, &P_release, 1) == -1) { perror("P release"); break; }
    }

    fclose(out);
    pthread_exit(0);
}

int main(int argc, char *argv[]) {

    setvbuf(stdout, NULL, _IONBF, 0);

    int rc = 0;
    void *cr = NULL, *pr = NULL;
    union semun arg;
    key_t key;
    pthread_t prod, cons;

    if (argc > 1) {
        int v = atoi(argv[1]);
        if (v > 0) limit = v;
    }

    printf("Limit set to %d\n", limit);

    int fd = open("foo", O_CREAT | O_RDWR, 0666);
    if (fd >= 0) close(fd);

    key = ftok("foo", 'A');
    if (key == (key_t)-1) {
        perror("ftok");
        rc = 1;
        goto cleanup;
    }

    semid = semget(key, 2, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("semget");
        rc = 1;
        goto cleanup;
    }

    printf("Created semaphore with ID: %d\n", semid);

    arg.val = 1;
    semctl(semid, PSEM, SETVAL, arg);
    printf("PSEM initial val: %d\n", semctl(semid, PSEM, GETVAL, 0));

    arg.val = 0;
    semctl(semid, CSEM, SETVAL, arg);
    printf("CSEM initial val: %d\n", semctl(semid, CSEM, GETVAL, 0));

    P_grab.sem_num = PSEM;   P_grab.sem_op = -1; P_grab.sem_flg = SEM_UNDO;
    P_release.sem_num = PSEM;P_release.sem_op = +1; P_release.sem_flg = SEM_UNDO;
    C_grab.sem_num = CSEM;   C_grab.sem_op = -1; C_grab.sem_flg = SEM_UNDO;
    C_release.sem_num = CSEM;C_release.sem_op = +1; C_release.sem_flg = SEM_UNDO;

    if (pthread_create(&cons, NULL, consumer, NULL) != 0) { perror("pthread cons"); rc = 1; goto cleanup; }
    if (pthread_create(&prod, NULL, producer, NULL) != 0) { perror("pthread prod"); rc = 1; goto cleanup; }

    pthread_join(cons, &cr);
    pthread_join(prod, &pr);

    printf("consumer exit code: %ld\n", (long)cr);
    printf("producer exit code: %ld\n", (long)pr);

cleanup:
    if (semid != -1) {
        printf("Deleting semaphores with ID: %d\n", semid);
        semctl(semid, 0, IPC_RMID, 0);
    }

    return rc;
}

