#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_SIZE     1000000
#define NUM_THREADS  6

typedef struct {
    int id;
    int start;
    int end;
} thread_data_t;

static int arr[MAX_SIZE];
static int count_elems = 0;

void *double_slice(void *arg) {
    thread_data_t *td = arg;
    printf("Thread data: id=%d start=%d end=%d\n", td->id, td->start, td->end);
    for (int i = td->start; i < td->end; i++) {
        arr[i] *= 2;
    }
    printf("Thread %d done with task.\n", td->id);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FILE *in = fopen(argv[1], "r");
    if (!in) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    while (count_elems < MAX_SIZE && fscanf(in, "%d", &arr[count_elems]) == 1) {
        count_elems++;
    }
    fclose(in);
    printf("Read in %d integers from file %s.\n", count_elems, argv[1]);

    FILE *out = fopen(argv[2], "w");
    if (!out) {
        perror("Error opening output file");
        exit(EXIT_FAILURE);
    }

    if (count_elems == 0) {
        fclose(out);
        printf("0 doubled integers written to %s.\n", argv[2]);
        return 0;
    }

    int nthreads = NUM_THREADS;
    if (nthreads > count_elems) nthreads = count_elems;
    int chunk = count_elems / nthreads;
    if (chunk == 0) chunk = 1;
    printf("Passing %d elements to each child thread.\n", chunk);

    pthread_t threads[NUM_THREADS];
    thread_data_t tdata[NUM_THREADS];

    for (int i = 0; i < nthreads; i++) {
        tdata[i].id = i;
        tdata[i].start = i * chunk;
        tdata[i].end = (i == nthreads - 1) ? count_elems : (i + 1) * chunk;
        printf("Calling pthread_create for thread %d...\n", i);
        if (pthread_create(&threads[i], NULL, double_slice, &tdata[i]) != 0) {
            perror("pthread_create");
            fclose(out);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < nthreads; i++) {
        printf("Calling pthread_join for thread %d...\n", i);
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            fclose(out);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < count_elems; i++) {
        fprintf(out, "%d\n", arr[i]);
    }
    fclose(out);
    printf("%d doubled integers written to %s.\n", count_elems, argv[2]);
    return 0;
}

