#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/wait.h>
#include <pthread.h>
#include <stdint.h>
#include <inttypes.h>

typedef struct
{
   int      *a;
   int      *b;
   long     sum;
   int      veclen;
} Dotdata;

#define NUMTHRDS    6
#define VECLEN    100

Dotdata dotstr;               /* global so all threads can see and use it */

pthread_t callThd[NUMTHRDS];
pthread_mutex_t mutexsum;     /* use a mutex to protect the dot product */
int pipefd[2];

/* thread function */
void *dotprod(void *arg)
{
   uintptr_t offset = (uintptr_t)arg;
   int i, start, end, len;
   int mysum, *x, *y;

   printf("Thread offset: %" PRIuPTR "\n", offset);

   len = dotstr.veclen;
   start = offset * len;
   end   = start + len;
   x = dotstr.a;
   y = dotstr.b;

   mysum = 0;
   for (i=start; i < end ; i++)
   {
      mysum += (x[i] * y[i]);
   }

   pthread_mutex_lock(&mutexsum);
   dotstr.sum += mysum;
   pthread_mutex_unlock(&mutexsum);

   char buf[64];
   int n = snprintf(buf, sizeof(buf), "%d\n", mysum);
   if (n > 0) {
      int written = 0;
      while (written < n) {
         ssize_t w = write(pipefd[1], buf + written, n - written);
         if (w < 0) {
            perror("write");
            break;
         }
         written += (int)w;
      }
   }

   pthread_exit((void*) 0);
}

int main (int argc, char *argv[])
{
   unsigned long i;
   int *a, *b;
   void *status;

   printf("sizeof(size_t) is %zu\n", sizeof(size_t));

   /* Assign storage and initialize values in the vectors */
   /* Security Note from Melissa: 
    *
    * Don't use an allocation like this (passing a math expression to malloc())
    * with user-provided parameters without first verifying that the product 
    * fits in size_t space. 
    *
    * A user could provide a number that pushes the product above the size_t 
    * max, at which point the calculation to malloc() would overflow and wrap 
    * back around to the start of the range.
    *
    * For example, if the size_t max is 2^64 - 1 and the product is 2^64 + 8, 
    * malloc() would only allocate 8 bytes due to the overflow on multiply. 
    * But the initialization loop here in main and the thread function would 
    * assume there are 2^64 + 8 bytes and would go around clobbering a LARGE 
    * portion of virtual memory that isn't actually allocated to the vectors.*/

   if (pipe(pipefd) == -1) {
      perror("pipe");
      exit(1);
   }

   pid_t child = fork();
   if (child < 0) {
      perror("fork");
      exit(1);
   }

   if (child == 0) {
      if (close(pipefd[1]) == -1) {
         perror("child close write-end");
         _exit(1);
      }

      long child_sum = 0;
      FILE *rf = fdopen(pipefd[0], "r");
      if (!rf) {
         perror("fdopen");
         _exit(1);
      }

      char line[128];
      while (fgets(line, sizeof(line), rf) != NULL) {
         long v = strtol(line, NULL, 10);
         child_sum += v;
      }

      printf("The child sum is %ld\n", child_sum);
      fclose(rf);
      _exit(0);
   }

   if (close(pipefd[0]) == -1) {
      perror("parent close read-end");
   }

   a = (int*) malloc (NUMTHRDS*VECLEN*sizeof(int));
   b = (int*) malloc (NUMTHRDS*VECLEN*sizeof(int));

   for (i=0; i < VECLEN*NUMTHRDS; i++)
   {
      a[i] = 1;
      b[i] = (i+1); /* compute the sum of integers from 1 to VECLEN*NUMTHRDS*/
   }

   dotstr.veclen = VECLEN;
   dotstr.a = a;
   dotstr.b = b;
   dotstr.sum=0;

   pthread_mutex_init(&mutexsum, NULL);

   /* create NUMTHRDS threads */
   for(i=0; i < NUMTHRDS; i++)
   {
      pthread_create(&callThd[i], NULL, dotprod, (void *)i);
   }

   /* wait on all the threads to finish */
   for(i=0; i<NUMTHRDS; i++)
   {
      pthread_join(callThd[i], &status);
   }

   if (close(pipefd[1]) == -1) {
      perror("parent close write-end");
   }

   printf ("Correctness check in parent. dotstr.sum = %ld \n", dotstr.sum);

   int status_code;
   waitpid(child, &status_code, 0);
   printf("child exited with exit code %d\n", WEXITSTATUS(status_code));

   free (a);
   free (b);
   pthread_mutex_destroy(&mutexsum);
   return 0;
}

