#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

#define _XOPEN_SOURCE 700
#define MAX_ARRAY_SIZE   2000000
#define MAX_FILENAME_LEN 256
#define NTHREADS         6

union semun {
    int              val;
    struct semid_ds *buf;
    unsigned short  *array;
    struct seminfo  *__buf;
};

typedef struct {
    int tid;
    int start;
    int end;
} thread_data_t;

static int           g_arr[MAX_ARRAY_SIZE];
static int           g_count = 0;
static int64_t       g_sum   = 0;
static union semun   g_semun;
static int           g_semid = -1;
static struct sembuf g_wait_ops[2];
static struct sembuf g_signal_op[1];

static void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

static void *worker(void *arg) {
    thread_data_t *td = (thread_data_t *)arg;
    int64_t local_sum = 0;
    printf("Thread data: id=%d start=%d end=%d\n", td->tid, td->start, td->end);
    for (int i = td->start; i < td->end; ++i) local_sum += (int64_t)g_arr[i];
    printf("Thread %d: Local sum is %ld\n", td->tid, (long)local_sum);
    if (semop(g_semid, g_wait_ops, 2) < 0) die("semop wait");
    printf("Thread %d requesting semaphore access... updating sum.\n", td->tid);
    g_sum += local_sum;
    printf("Thread %d releasing semaphore.\n", td->tid);
    if (semop(g_semid, g_signal_op, 1) < 0) die("semop signal");
    printf("Thread %d done with task.\n", td->tid);
    return NULL;
}

static void read_input_file(const char *fname) {
    FILE *fp = fopen(fname, "r");
    if (!fp) die("fopen input");
    int x;
    while (g_count < MAX_ARRAY_SIZE && fscanf(fp, "%d", &x) == 1) g_arr[g_count++] = x;
    fclose(fp);
    if (g_count == 0) {
        fprintf(stderr, "No integers read from %s\n", fname);
        exit(EXIT_FAILURE);
    }
    printf("Read in %d integers from file %s.\n", g_count, fname);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "USAGE: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    read_input_file(argv[1]);

    const int chunk = g_count / NTHREADS;
    if (chunk == 0) {
        fprintf(stderr, "Not enough elements (%d) for %d threads.\n", g_count, NTHREADS);
        return EXIT_FAILURE;
    }
    printf("Passing %d elements to each child thread.\n", chunk);

    g_sum = 0;

    char cwd[256];
    if (!getcwd(cwd, sizeof(cwd))) die("getcwd");
    strncat(cwd, "/foo", sizeof(cwd) - strlen(cwd) - 1);
    FILE *f = fopen(cwd, "a");
    if (!f) die("fopen foo");
    fclose(f);

    key_t ipckey = ftok(cwd, 77);
    if (ipckey == (key_t)-1) die("ftok");

    g_semid = semget(ipckey, 1, 0666 | IPC_CREAT);
    if (g_semid < 0) die("semget");

    g_semun.val = 0;
    if (semctl(g_semid, 0, SETVAL, g_semun) < 0) die("semctl SETVAL");

    g_wait_ops[0].sem_num = 0; g_wait_ops[0].sem_flg = SEM_UNDO; g_wait_ops[0].sem_op = 0;
    g_wait_ops[1].sem_num = 0; g_wait_ops[1].sem_flg = SEM_UNDO; g_wait_ops[1].sem_op = +1;
    g_signal_op[0].sem_num = 0; g_signal_op[0].sem_flg = SEM_UNDO; g_signal_op[0].sem_op = -1;

    pthread_t threads[NTHREADS];
    thread_data_t tdata[NTHREADS];

    for (int i = 0; i < NTHREADS; ++i) {
        int start = i * chunk;
        int end   = (i == NTHREADS - 1) ? g_count : (i * chunk + chunk);
        tdata[i].tid = i;
        tdata[i].start = start;
        tdata[i].end = end;
        printf("Calling pthread_create for thread %d...\n", i);
        if (pthread_create(&threads[i], NULL, worker, &tdata[i]) != 0) die("pthread_create");
    }

    for (int i = 0; i < NTHREADS; ++i) {
        printf("Calling pthread_join for thread %d...\n", i);
        if (pthread_join(threads[i], NULL) != 0) die("pthread_join");
    }

    printf("Overall sum is %ld\n", (long)g_sum);

    if (semctl(g_semid, 0, IPC_RMID) < 0) die("semctl IPC_RMID");
    return EXIT_SUCCESS;
}

