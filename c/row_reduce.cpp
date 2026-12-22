/*  file:    row_reduce.cpp
    project: lab09 cmps 360 
    purpose: demonstrate the impact of nice values on CPU intensive process

       $ g++ -o row_reduce row_reduce.cpp -lm 
       $ time ./row_reduce 2>/dev/null
       $ time nice -n +5 ./row_reduce 2>/dev/null
       $ time nice -n +10 ./row_reduce 2>/dev/null

    this program takes a (complex) matrix of size ROWS x ROWS+1 (such as one 
    might use in solving the matrix/vector equation AX = Y):

      x_0   x_1   x_2   x_3 ...         y

      1.0   0.0   0.0   0.0         0.0
      0.0   1.0   0.0   0.0         1.0
      0.0   0.0   1.0   0.0         2.0
      ...
      0.0   0.0   0.0   0.0         ROWS-1

      whose solution is x_k = k for k = 0, 1, 2, ... , ROWS-1,
      scrambles it using random elementary row operations, 
      (re)normalizes it, and then solves the system using Gaussian 
      elimination, again with elementary row operations. It is 
      simply a test of a computation-bound program (very little 
      I/O is done). If you want to see the full operational
      details as the program runs, compile with "-DDEBUG" but
      NOTE that this will generate LOTS of output to stderr.
                           CPP
      To compile this as a C++ program, do either      CPP
                           CPP
        g++ -g -DCPP row_reduce.cpp -o a.out_plus
                           CPP
      or (with optimization)               CPP
                           CPP
        g++ -g -O2 -DCPP row_reduce.cpp -o a.out_plus_O2
                           CPP
      Note that you MUST add "-DCPP" on the g++        CPP
      invocation line, otherwise it will NOT compile.      CPP
      To make an ANSI C program from this source, do      CPP
                           CPP
        grep -v CPP row_reduce.cpp > row_reduce.c

      Do C-compilation (without/with optimization)

        gcc -g -lm row_reduce.c 
        gcc -g -lm -O2 row_reduce.c -o a.out_O2

      You can do these four compilations using the Makefile and
      the command

        make comparison
        make clean

      Compare sizes of the executables as well as VSZ and RSS,
      for each of the four versions. Check the memory map with
      "pmap -x {PID of process}". Time the programs with

        /usr/bin/time -p {name of executable}   

      On sleipnir (with ROWS=1024) I got the following results:

single-thread                 exec.   VSZ   RSS
 test prog      executable    bytes  kbyte kbyte    user times (four trials)
-------------- ------------- ------- ----- ----- ------------------------------
 C++ no opt.    a.out_plus    58428  23660 17504  55.55 55.04 56.87 58.68 sec
 C++ with "-O2" a.out_plus_O2 60370  23660 17496  19.44 19.55 19.45 19.08 sec
 C no opt.   a.out          21783  20540 16964  34.80 34.98 34.13 35.71 sec
 C with "-O2"   a.out_O2      21245  20536 16956   9.41  9.21  9.04  9.18 sec

                     Marc Thomas */

#if defined(CPP)                       /* CPP */
#include <iostream>      /* C++ I/O            CPP */
using namespace std;      /*                    CPP */
#else                             /* CPP */
#endif                             /*   CPP */
            /* C I/O */
#include <stdio.h>      /* K&R C stream I/O  */
#include <stdlib.h>      /* ANSI C stream I/O  */
#include <unistd.h>      /* standard Unix functions */
#include <math.h>      /* math functions */
#include <time.h>      /* needed for time() and random seed */
#include <errno.h>      /* for perror() */

/* uncomment if you want to reduce priority from the inside
#define   ADD_NICE   19   reduce our priority (positive numbers have lower 
         priority) to be NICE to other users 
*/
#define   ROWS    1024   /* control the algorithm complexity. if you want
         to see the workings of the program set ROWS to a
         small number, like 8, and compile with "-DDEBUG" */
#define TOLERANCE 0.005 /* set tolerance for comparison of final
         solution of the linear system to theoretical */
#define SPOWER   1.20   /* this adjusts how much "scrambling" of the
         original matrix is done. As one increases SPOWER
         to larger values (e.g. try 1.47-1.50) roundoff and
         underflow errors start to occur */

#if defined(CPP)                       /* CPP */
         /* C++: define a complex number as a CLASS      CPP */
class complex {                          /* CPP */
private:                          /* CPP */
   double   real_part;                    /* CPP */
   double   imag_part;                    /* CPP */
public:                             /* CPP */
   complex (double r = 0.0, double i = 0.0); /* constructor       CPP */
   void   init(double, double);   /* (re)set complex values    CPP */  
   double   real(void);   /* returns real part          CPP */
   double   imag(void);   /* returns imaginary part      CPP */
   double   norm(void);   /* returns norm          CPP */
   double   norm_2(void);   /* returns norm squared         CPP */
   void   cprintf(FILE *fp, int f, int p);           /* CPP */
   friend complex operator+(complex z, complex w);           /* CPP */
   friend complex operator-(complex z, complex w);           /* CPP */
   friend complex operator*(complex z, complex w);           /* CPP */
   friend complex operator/(complex z, complex w);           /* CPP */
};                             /* CPP */
#else                             /* CPP */
         /* C: define a complex number as a STRUCT */
struct   _complex{
   double   real;
   double   imag;
};
         /* make "complex" a typedef for "struct _complex" 
         so that we just have to type "complex" -- note that 
         this is NOT possible with the pre-processor 
         operation #define (why?) */
typedef struct _complex complex;
         /* define some useful C-preprocessor macros
         for norm, norm_squared, mult, inversion, etc. */
#define   complex_norm(x)      \
      sqrt(((x).real * (x).real) + ((x).imag * (x).imag))
#define   complex_norm_2(x)   \
          (((x).real * (x).real) + ((x).imag * (x).imag))
         /* in the next macro t is a temporary double, x, 
         y, and z are complex, and z = x * y.  the 
         temporary t is NEEDED if z = x or z = y */
#define   complex_mult(t,z,x,y)   \
      t = ((x).real * (y).real) - ((x).imag * (y).imag); \
      (z).imag = ((x).real * (y).imag) + ((x).imag * (y).real); \
      (z).real = t; 
#endif                               /* CPP */
         /* we will implement a matrix as an array of
         ROWS pointers to complex vectors of dimension
         ROWS+1. this will make it EASY to swap rows:

      matrix[0] ->      { 1.0, 0.0, 0.0, ... , 0.0 }
      matrix[1] ->      { 0.0, 1.0, 0.0, ... , 1.0 }
      matrix[2] ->      { 0.0, 0.0, 1.0, ... , 2.0 }
      ...
      matrix[ROWS-1] -> { 0.0, 0.0, 0.0, ... , ROWS-1 }
                         
         note that the same definition works for C or C++ */
complex *matrix[ROWS];
            /* C/C++ function prototypes */
void print_matrix(complex *mt[]);
void renorm_matrix(complex *mt[], double scale);
void elem_row_oper(complex *mt[], int s, int d, complex z);
void scale_row_oper(complex *mt[], int s, complex z);
void find_max_min(complex *mt[], double *max, double *min);
int  find_pivot_row(complex *mt[], int kth_var);

/* -------------------------------------------------------------------- */

int main(int argc, char *argv[], char *envp[])
   {
   int   i, j, k, src_row, dest_row, pivot, flag;
   double   norm, norm_squared, min_norm, max_norm;
   complex   lambda, lambda_inverse, tempc;
   complex *tmpptr;

#if defined(CPP)                          /* CPP */
   complex comp_0(0.0, 0.0);/* the constant 0.0 + 0.0i      CPP */
   complex comp_1(1.0, 0.0);/* the constant 1.0 + 0.0i      CPP */
                                 /* CPP */
   ios::sync_with_stdio();   /* a static memeber function in      CPP
               the class ios. it allows us     CPP
               to mix C++ and C type I/O       CPP */
#endif                             /* CPP */
   srand(time(0));      /* randomize the seed by calling
               time() with a NULL pointer */

#if defined(ADD_NICE)   
   if (nice(ADD_NICE) < 0)      /* reduce our priority */
      {
      perror("nice: ");
      exit(-1);
      }
#endif

#if defined(CPP)                          /* CPP */
            /* C++ ALLOCATE and INITIALIZE matrix   CPP 
            with new.            CPP */
   fprintf(stderr,                     /* CPP */
     "\n C++ allocating(new)/initializing %d X %d matrix ... ", /* CPP */
      ROWS, ROWS+1);                    /* CPP */
   for (i = 0 ; i < ROWS ; i++ )                 /* CPP */
      {                       /* CPP */
      matrix[i] = new complex[ROWS+1];           /* CPP */
            /* at this point all values are zero   CPP */
      for (j = 0 ; j < ROWS ; j++)              /* CPP */
         {                    /* CPP */
         if (i == j)                 /* CPP */
            matrix[i][j].init(1.0, 0.0);        /* CPP */
         else                    /* CPP */
            matrix[i][j].init(0.0, 0.0);        /* CPP */
         }  /* end of for (j = 0..          CPP */
      matrix[i][ROWS].init((double)i, 0.0);           /* CPP */
      }  /* end of for (i = 0..             CPP */
#else                             /* CPP */
            /* C ALLOCATE matrix with malloc() */
   fprintf(stderr, "\n C allocating(malloc) %d X %d matrix ... ",
      ROWS, ROWS+1);
   for (i = 0 ; i < ROWS ; i++ )
      {
      matrix[i] = (complex *)malloc( 
         (ROWS+1)*sizeof(complex));
      if (matrix[i] == (complex *)NULL)
         {
         perror("\n fatal error malloc: ");
         exit(-1);
         }
      }  /* end of for (i = 0.. */

            /* C INITIALIZE matrix */
   fprintf(stderr, "\n initializing %d X %d matrix ... ",
      ROWS, ROWS+1);
   for (i = 0 ; i < ROWS ; i++ )
      {
      for (j = 0 ; j < ROWS ; j++)
         {
         if (i == j)
            matrix[i][j].real = 1.0;
         else
            matrix[i][j].real = 0.0;
         matrix[i][j].imag = 0.0;
         }  /* end of for (j = 0.. */
      matrix[i][ROWS].real = (double)i;
      matrix[i][ROWS].imag = 0.0;
      }  /* end of for (i = 0.. */
#endif                             /* CPP */
   print_matrix(matrix);   /* show starting matrix */

            /* SCRAMBLE matrix: we pick a random row
            (src_row), a random complex constant (lambda) 
            whose absolute value is roughly between 
            0.5 and 2.0, and another random row (dest_row) 
            and we replace

   matrix[dest_row] by   matrix[dest_row] + lambda*matrix[src_row] 

            we do this (ROWS)^SPOWER times. the solution 
            to the system is, of course, unchanged with
            real numbers, but floating point representation
            introduces small errors */
   fprintf(stderr, "\n scrambling %d X %d matrix ... ",
      ROWS, ROWS+1);
   for (k = 0 ; k < (int)(pow((double)ROWS, SPOWER)) ; k++)
      {
      src_row = rand() % ROWS;
      dest_row = rand() % ROWS;
      while (dest_row == src_row)   /* make different */
         {
         dest_row = rand() % ROWS;
         }
again:                  /* first pick two random
               reals between +/- cuberoot(2.0), which
               is approx. 1.2 and normalize. */
#if defined(CPP)                          /* CPP */
      lambda.init(                    /* CPP */
        -1.2 + 2.4*((double)rand()/(double)RAND_MAX),        /* CPP */
        -1.2 + 2.4*((double)rand()/(double)RAND_MAX));     /* CPP */
      norm = lambda.norm();                 /* CPP */
      if (norm < 0.75)                 /* CPP */
         {                    /* CPP */
         goto again;                 /* CPP */
         }                    /* CPP */
      else if (norm > 1.2)                 /* CPP */
         {                    /* CPP */
         lambda.init(                 /* CPP */
            1.2*lambda.real()/norm,           /* CPP */
            1.2*lambda.imag()/norm);           /* CPP */
         }                    /* CPP */
#else                             /* CPP */
      lambda.real = -1.2 + 2.4*((double)rand()/(double)RAND_MAX);
      lambda.imag = -1.2 + 2.4*((double)rand()/(double)RAND_MAX);
                  /* macro for norm */
      norm = complex_norm(lambda);
      if (norm < 0.75)
         {
         goto again;   
         }
      else if (norm > 1.2)
         {
         lambda.real = 1.2*lambda.real/norm;
         lambda.imag = 1.2*lambda.imag/norm;
         }
#endif                             /* CPP */
#if defined(DEBUG)         /* *** DIAGNOSTIC *** */
#if defined(CPP)                          /* CPP */
      if (lambda.imag() < 0.0)              /* CPP */
        fprintf(stderr,                  /* CPP */
 "\n   src_row=%4d dest_row=%4d lambda=%5.2f %5.2fi norm=%5.2f",     /* CPP */
     src_row, dest_row, lambda.real(), lambda.imag(), norm);    /* CPP */
      else                       /* CPP */
        fprintf(stderr,                  /* CPP */
 "\n   src_row=%4d dest_row=%4d lambda=%5.2f+%5.2fi norm=%5.2f",     /* CPP */
     src_row, dest_row, lambda.real(), lambda.imag(), norm);    /* CPP */
#else                             /* CPP */
      if (lambda.imag < 0.0)
        fprintf(stderr, 
 "\n   src_row=%4d dest_row=%4d lambda=%5.2f %5.2fi norm=%5.2f",
     src_row, dest_row, lambda.real, lambda.imag, norm);
      else
        fprintf(stderr, 
 "\n   src_row=%4d dest_row=%4d lambda=%5.2f+%5.2fi norm=%5.2f",
     src_row, dest_row, lambda.real, lambda.imag, norm);
#endif                             /* CPP */
#endif
                  /* do the operation */
      elem_row_oper(matrix, src_row, dest_row, lambda);
      }  /* end of for (k = 0.. */
                  /* find largest and smallest
               entry by norm */
   find_max_min(matrix, &max_norm, &min_norm);
   fprintf(stderr, "\n ... min_norm=%.2f max_norm=%.2f ",
         min_norm, max_norm);   
/* *** OLD: ENTRIES TOO LARGE ***
   print_matrix(matrix);   */

            /* RENORM matrix so that each complex entry 
            is less than 100.0 in norm */
   fprintf(stderr, "\n renorming %d X %d matrix ... ",
      ROWS, ROWS+1);
   renorm_matrix(matrix, max_norm/99.99);
                  /* check the norm (again) */
   find_max_min(matrix, &max_norm, &min_norm);
   fprintf(stderr, "\n ... min_norm=%.2f max_norm=%.2f ",
         min_norm, max_norm);   
   print_matrix(matrix);   /* show scrambled and renormed matrix */

            /* start GAUSSIAN elimination by row 
            reduction */
   fprintf(stderr, "\n starting row reduction of %d X %d matrix ... ",
      ROWS, ROWS+1);

   for (k = 0 ; k < ROWS ; k++)       /* work on x_k column */
      {
                  /* show progress */
      if ( (k > 0) && ((k % 100) == 0) )
         fprintf(stderr,
            "\n ... on row %4d of %d X %d matrix ... ",
            k, ROWS, ROWS+1);
                  /* find the kth-pivot row */
      pivot = find_pivot_row(matrix, k);
                  /* swap rows k and pivot */
      tmpptr = matrix[k];
      matrix[k] = matrix[pivot];
      matrix[pivot] = tmpptr;
#if defined(DEBUG)         /* *** DIAGNOSTIC *** */
      fprintf(stderr, 
        "\n   pivot row=%d, swapping rows %d and %d ... ",
         pivot, k, pivot);
      print_matrix(matrix);   /* show matrix reduction in progress */
#endif
#if defined(CPP)                          /* CPP */
      lambda = matrix[k][k];                 /* CPP */
      norm_squared = lambda.norm_2();              /* CPP */
#else                             /* CPP */
      lambda.real = matrix[k][k].real;
      lambda.imag = matrix[k][k].imag;
                  /* macro for norm squared */
      norm_squared = complex_norm_2(lambda);
#endif                             /* CPP */
      if ( norm_squared == 0.0)   /* insurance */
         {
         fprintf(stderr,
           "\n *** main: fatal error, norm zero at k=%d", k);
         exit(-1);
         }
                  /* the reciprocal of the
               complex number a + bi is 
               a/(a*a + b*b) - b/(a*a + b*b) */
#if defined(CPP)                          /* CPP */
      lambda_inverse = comp_1/lambda;                   /* CPP */
#else                             /* CPP */
      lambda_inverse.real = lambda.real/norm_squared;   
      lambda_inverse.imag = -lambda.imag/norm_squared;
#endif                             /* CPP */
#if defined(DEBUG)         /* *** DIAGNOSTIC *** */
#if defined(CPP)                          /* CPP */
      fprintf(stderr,                    /* CPP */
     "\n   lambda=%9.6f+%9.6f lambda_inverse=%8.2f+%8.2f",      /* CPP */
        lambda.real(), lambda.imag(),            /* CPP */
        lambda_inverse.real(), lambda_inverse.imag());     /* CPP */
#else                             /* CPP */
      fprintf(stderr,
     "\n   lambda=%9.6f+%9.6f lambda_inverse=%8.2f+%8.2f",
        lambda.real, lambda.imag, 
        lambda_inverse.real, lambda_inverse.imag);
#endif                             /* CPP */
#endif
                  /* scale the kth row so that
               its kth entry is 1.0 */
      scale_row_oper(matrix, k, lambda_inverse);

                  /* zero out kth entry in
               rows k+1 to ROWS-1 */
      for (i = 0 ; i < ROWS ; i++)
         {
         if (i == k)
            continue;   /* this is the pivot row */
#if defined(CPP)                          /* CPP */
         tempc = matrix[i][k];              /* CPP */
         norm_squared = tempc.norm_2();           /* CPP */
#else                             /* CPP */
         tempc.real = matrix[i][k].real;
         tempc.imag = matrix[i][k].imag;
                  /* macro for norm squared */
         norm_squared = complex_norm_2(tempc);
#endif                             /* CPP */
         if (norm_squared == 0.0)
            continue;   /* nothing to do, otherwise
                    add minus tempc times k-th row
               to i-th row */
#if defined(CPP)                          /* CPP */
         tempc = comp_0 - tempc;              /* CPP */
#else                             /* CPP */
         tempc.real = -tempc.real;
         tempc.imag = -tempc.imag;
#endif                             /* CPP */
         elem_row_oper(matrix, k, i, tempc);
         }  /* end of for (i = 0.. */

#if defined(DEBUG)         /* *** DIAGNOSTIC *** */
      print_matrix(matrix);   /* show matrix reduction in progress */
#endif
      }  /* end of for (k = 0.. */
   print_matrix(matrix);   /* show computed solution matrix */

            /* CHECK solution computed above to 
            theoretical solution: x_k = k */
   fprintf(stderr, "\n checking solution of %d X %d linear system ... ",
      ROWS, ROWS+1);
   flag = 0;
   for (k = 0 ; k < ROWS ; k++)       /* check x_k value */
      {
                  /* the exact solution of
               the linear system is: x_k = k */
#if defined(CPP)                          /* CPP */
      tempc.init(matrix[k][ROWS].real() - (double)k,        /* CPP */
            matrix[k][ROWS].imag());           /* CPP */
      norm_squared = tempc.norm_2();              /* CPP */
#else                             /* CPP */
      tempc.real = matrix[k][ROWS].real - (double)k;
      tempc.imag = matrix[k][ROWS].imag - 0.0; 
                  /* macro for norm squared */
      norm_squared = complex_norm_2(tempc);
#endif                             /* CPP */
      if (norm_squared > TOLERANCE)
         {
            /* show any discrepancies */
         flag = 1;
#if defined(CPP)                          /* CPP */
            fprintf(stderr,              /* CPP */
 "\n   actual solution (%8.3f) differs from computed (", (double)k); /* CPP */
         matrix[k][ROWS].cprintf(stderr, 8, 3);        /* CPP */
            fprintf(stderr, ")");           /* CPP */
#else                             /* CPP */
         if (matrix[k][ROWS].imag < 0.0)
            fprintf(stderr,
 "\n   actual solution (%8.3f) differs from computed (%8.3f %8.3fi)",
   (double)k, matrix[k][ROWS].real, matrix[k][ROWS].imag);
         else
            fprintf(stderr,
 "\n   actual solution (%8.3f) differs from computed (%8.3f+%8.3fi)",
   (double)k, matrix[k][ROWS].real, matrix[k][ROWS].imag);
#endif                             /* CPP */
         }
      }  /* end of for (k = 0.. */
   if (flag == 0)
      fprintf(stderr, "\n solution is valid.");

   fprintf(stderr, "\n\n");   /* space a few lines at end */
   return(0);
   }  /* end of main */

/* -------------------------------------------------------------------- */

#define   MAX_SIZE 4   /* we only have room for 4 x 5 */

void print_matrix(complex *mt[])
      /* this function takes a ROWS X ROWS+1 matrix and prints
   only the upper left corner of the together with the y-values (last 
   column) to standard error. */
   {
   int   i, j, max_size;

   if (ROWS > MAX_SIZE) 
      max_size = MAX_SIZE;  
   else
      max_size = ROWS;

   for (i = 0 ; i < max_size ; i++)
      {
      fprintf(stderr, "\n");         /* newline */
      for (j = 0 ; j < max_size ; j++)
         {
#if defined(CPP)                       /* CPP */
         mt[i][j].cprintf(stderr, 6, 2);             /* CPP */
         fprintf(stderr, " ");              /* CPP */
#else                             /* CPP */
         if (mt[i][j].imag < 0.0)
            fprintf(stderr, "%6.2f %6.2fi ", 
              mt[i][j].real, mt[i][j].imag);
         else
            fprintf(stderr, "%6.2f+%6.2fi ", 
              mt[i][j].real, mt[i][j].imag);
#endif                             /* CPP */
         }  /* end of for (j = 0.. */
                  /* add y-value at end */
#if defined(CPP)                       /* CPP */
      fprintf(stderr, "  ");                 /* CPP */
      mt[i][ROWS].cprintf(stderr, 6, 2);           /* CPP */
#else                             /* CPP */
      if (mt[i][ROWS].imag < 0.0)
         fprintf(stderr, "  %6.2f %6.2fi", 
           mt[i][ROWS].real, mt[i][ROWS].imag);
      else
         fprintf(stderr, "  %6.2f+%6.2fi", 
           mt[i][ROWS].real, mt[i][ROWS].imag);
#endif                             /* CPP */
      }  /* end of for (i = 0.. */
   return;
   }  /* end of print_matrix */   

/* -------------------------------------------------------------------- */

void renorm_matrix(complex *mt[], double scale)
      /* this function takes a ROWS X ROWS+1 matrix and
   a scale factor and divides each complex entry by the scale factor */
   {
   int   i, j;
#if defined(CPP)                       /* CPP */
   complex   comp_scale(scale, 0.0);                 /* CPP */
#endif                             /* CPP */
               /* insurance */
   if (scale < 0.0)
      {
      fprintf(stderr, 
        "\n *** renorm_matrix: fatal error scalel=%f.2 *** \n",
         scale);
      return;
      }
   for (i = 0 ; i < ROWS ; i++)   /* run through all entries */
      {
      for (j = 0 ; j <= ROWS ; j++)
         {
#if defined(CPP)                       /* CPP */
         mt[i][j] = mt[i][j]/comp_scale;           /* CPP */
#else                             /* CPP */
         mt[i][j].real = (mt[i][j].real)/scale;
         mt[i][j].imag = (mt[i][j].imag)/scale;
#endif                             /* CPP */
         }  /* end of for (j = 0.. */
      }  /* end of for (i = 0.. */
   return;
   }  /* end of renorm_matrix */

/* -------------------------------------------------------------------- */

void elem_row_oper(complex *mt[], int s, int d, complex z)
      /* this function takes a ROWS X ROWS+1 matrix and adds
   z*(row s) to (row d) */
   {
   int   j;
   double   temp;         /* don't change .real until .imag
               has been computed */
               /* insurance */
   if ( (s < 0) || (s >= ROWS) || (d < 0) || (d >= ROWS) )
      {
      fprintf(stderr, 
        "\n *** elem_row_operation: fatal error s=%d d=%d ***\n",
         s, d);
      return;
      }
   for (j = 0 ; j <= ROWS ; j++)   /* run through all entries */
      {
#if defined(CPP)                       /* CPP */
      mt[d][j] = mt[d][j] + (z * mt[s][j]);           /* CPP */
#else                             /* CPP */
      temp = mt[d][j].real + (z.real * mt[s][j].real -
               z.imag * mt[s][j].imag);
      mt[d][j].imag = mt[d][j].imag + (z.imag * mt[s][j].real +
               z.real * mt[s][j].imag);
      mt[d][j].real = temp; 
#endif                               /* CPP */
      }  /* end of for (j = 0.. */
   return;
   }  /* end of elem_row_oper */

/* -------------------------------------------------------------------- */

void scale_row_oper(complex *mt[], int s, complex z)
      /* this function takes a ROWS X ROWS+1 matrix and
   multiples row s by the scale factor z */
   {
   int   j;
   double   temp;         /* don't change .real until .imag
               has been computed */

   for (j = 0 ; j <= ROWS ; j++)   /* run through all entries */
      {
#if defined(CPP)                       /* CPP */
      mt[s][j] = mt[s][j] * z;              /* CPP */
#else                             /* CPP */
               /* macro: mt[s][j] = mt[s][j] * z */
      complex_mult(temp,mt[s][j],mt[s][j],z)
#endif                               /* CPP */
      }  /* end of for (j = 0.. */

   return;
   }  /* end of scale_row_oper */

/* -------------------------------------------------------------------- */

void find_max_min(complex *mt[], double *max, double *min)
      /* this function takes a ROWS X ROWS+1 matrix, computes
   the norm of each complex entry, and returns the largest and
   the smallest norm */
   {
   int   i, j;
   double   norm, l_norm, s_norm;

   s_norm = 99999999.0;
   l_norm = 0.0;
   for (i = 0 ; i < ROWS ; i++)
      {
      for (j = 0 ; j <= ROWS ; j++)
         {
#if defined(CPP)                       /* CPP */
         norm = mt[i][j].norm();              /* CPP */
#else                             /* CPP */
                  /* macro for norm */
         norm = complex_norm(mt[i][j]);
#endif                               /* CPP */
         if (norm < s_norm)
            s_norm = norm;
         if (norm > l_norm)
            l_norm = norm;   
         }  /* end of for (j = 0.. */
      }  /* end of for (i = 0.. */
   *max = l_norm;
   *min = s_norm;
   return;
   }  /* end of find_max_min */
   
/* -------------------------------------------------------------------- */

int  find_pivot_row(complex *mt[], int kth_var)
      /* this function takes a ROWS X ROWS+1 matrix, a k-th
   variable (0 <= k < ROWS), and finds the best row (chosen from
   k, k+1, ..., ROWS-1) to use as the pivot row. it is ASSUMED, of 
   course, that the upper left sub-matrix for j = 0, 1, ..., k-1 has 
   already been reduced to the identity matrix and that entries below 
   this sub matrix are zero, for example, if k = 3, we might have:

      x_0   x_1   x_2   x_3 ...         y

      1.0   0.0   0.0   3.4         1.1
      0.0   1.0   0.0   3.1         1.2
      0.0   0.0   1.0   0.3         2.7
      0.0   0.0   0.0   4.3         0.4
      ...
      0.0   0.0   0.0   6.1         0.0
      0.0   0.0   0.0   7.3         1.2 

   The choice of row involves looking at the row where the ratio of 
   ell-2 mass in the kth column compared to the ell-2 mass of the row 
   is largest. this will be adequate, although it is not optimal. */
   {
   int   i, j, best;
   double   norm_squared, best_ratio, ell2_ratio, ell2_row;
               /* insurance */
   if ( (kth_var < 0) || (kth_var >= ROWS) )
      {
      fprintf(stderr, 
        "\n *** find_pivot_row: fatal error kth_var=%d  ***\n",
         kth_var);
      return(kth_var);
      }
   best = -1;
   best_ratio = 0.0;
   for (i = kth_var ; i < ROWS ; i++)      /* row */
      {
      ell2_row = 0.0;
      for (j = kth_var ; j < ROWS ; j++)
         {
#if defined(CPP)                       /* CPP */
         ell2_row = ell2_row + mt[i][j].norm_2();     /* CPP */
#else                             /* CPP */
                  /* macro for norm squared */
         ell2_row = ell2_row + complex_norm_2(mt[i][j]);
#endif                               /* CPP */
         }  /* end of for (j = 0.. */
      if (ell2_row == 0.0)
         {
         fprintf(stderr,
        "\n *** find_pivot_point: fatal error zero row=%d ***\n",
            i);
         continue;      /* but, it shouldn't happen */   
         }
#if defined(CPP)                       /* CPP */
      norm_squared = mt[i][kth_var].norm_2();           /* CPP */
#else                             /* CPP */
                  /* macro for norm squared */
      norm_squared = complex_norm_2(mt[i][kth_var]);
#endif                               /* CPP */
      ell2_ratio = norm_squared/ell2_row;
      if (ell2_ratio > best_ratio)
         {
         best_ratio = ell2_ratio;
         best = i;
         }
      }  /* end of for (i = 0.. */
   if ( (best < 0) || (best >= ROWS) )
      {
      fprintf(stderr, 
        "\n *** find_pivot_row: fatal error best=%d  ***\n",
         best);
      return(kth_var);
      }
   return(best);
   }  /* end of find_pivot_row */

/* ==============================================================   CPP */
#if defined(CPP)                       /* CPP */
                             /* CPP */
   complex::complex(double r, double i)              /* CPP */
      /* this is the constructor function for class complex   CPP
   under instantiation, an object of type complex is created which CPP
   is essentially a block of memory containing the doubles    CPP
   .real_part and .imag_part and the addresses of the member    CPP
   functions.                      CPP */
   {                          /* CPP */
   real_part = r;                       /* CPP */
   imag_part = i;                       /* CPP */
   }                          /* CPP */
                             /* CPP */
void   complex::init(double r, double i)              /* CPP */
      /* this function (re) initializes the complex number   CPP */
   {                          /* CPP */
   real_part = r;                       /* CPP */
   imag_part = i;                       /* CPP */
   }                          /* CPP */
                             /* CPP */
double   complex::real(void)                    /* CPP */
      /* this function returns the real_part.         CPP */
   {                          /* CPP */
   return(real_part);                    /* CPP */
   }                          /* CPP */
                             /* CPP */
double   complex::imag(void)                    /* CPP */
      /* this function returns the imag_part.         CPP */
   {                          /* CPP */
   return(imag_part);                    /* CPP */
   }                          /* CPP */
                             /* CPP */
double   complex::norm(void)                    /* CPP */
      /* this function returns the norm.         CPP */
   {                          /* CPP */
   return(sqrt(real_part*real_part + imag_part*imag_part));     /* CPP */
   }                          /* CPP */
                             /* CPP */
double   complex::norm_2(void)                    /* CPP */
      /* this function returns the norm squared.      CPP */
   {                          /* CPP */
   return(real_part*real_part + imag_part*imag_part);        /* CPP */
   }                          /* CPP */
                             /* CPP */
void   complex::cprintf(FILE *fp, int f, int p)           /* CPP */
      /* this function prints a complex number to the      CPP 
   file specified by *fp, with field width f and precision      CPP
   p. it assumes that <stdio.h> has been included and that      CPP
   ios::sync_with_stdio() has been called.            CPP */
   {                          /* CPP */
   char   str[128];                    /* CPP */
   if (imag_part < 0.0)                    /* CPP */
      sprintf(str, "%%%d.%df %%%d.%dfi", f, p, f, p);        /* CPP */
   else                            /* CPP */
      sprintf(str, "%%%d.%df+%%%d.%dfi", f, p, f, p);        /* CPP */
   fprintf(fp, str, real_part, imag_part);              /* CPP */
   return;                          /* CPP */
   }                          /* CPP */
                             /* CPP */
complex operator+(complex z, complex w)                 /* CPP */
      /* this extends the definition of '+'          CPP
   to class complex.                       CPP */
   {                          /* CPP */
   double   r, i;                       /* CPP */
                             /* CPP */
   r = z.real_part + w.real_part;                 /* CPP */
   i = z.imag_part + w.imag_part;                 /* CPP */
   return(complex(r, i));                    /* CPP */
   }                          /* CPP */
                             /* CPP */
complex operator-(complex z, complex w)                 /* CPP */
      /* this extends the definition of '-'          CPP
   to class complex.                       CPP */
   {                          /* CPP */
   double   r, i;                       /* CPP */
                             /* CPP */
   r = z.real_part - w.real_part;                 /* CPP */
   i = z.imag_part - w.imag_part;                 /* CPP */
   return(complex(r, i));                    /* CPP */
   }                          /* CPP */
                             /* CPP */
complex operator*(complex z, complex w)                 /* CPP */
      /* this extends the definition of '*'             CPP
   to class complex.                  CPP */
   {                          /* CPP */
   double   r, i;                       /* CPP */
                             /* CPP */
   r = (z.real_part * w.real_part)               /* CPP */
      - (z.imag_part * w.imag_part);              /* CPP */
   i = (z.real_part * w.imag_part)               /* CPP */
      + (z.imag_part * w.real_part);              /* CPP */
   return(complex(r, i));                    /* CPP */
   }                          /* CPP */
                             /* CPP */
complex operator/(complex z, complex w)                 /* CPP */
      /* this extends the definition of '/'             CPP
   to class complex. the denominator, w, should NOT be zero   CPP */
   {                          /* CPP */
   double   r, i, wnorm;                    /* CPP */
                             /* CPP */
   wnorm = (w.real_part * w.real_part)               /* CPP */
      + (w.imag_part * w.imag_part);              /* CPP */
   r = ((z.real_part * w.real_part)               /* CPP */
      + (z.imag_part * w.imag_part))/wnorm;           /* CPP */
   i = ((z.imag_part * w.real_part)               /* CPP */
      - (z.real_part * w.imag_part))/wnorm;           /* CPP */
   return(complex(r, i));                    /* CPP */
   }                          /* CPP */
                             /* CPP */
#endif                             /* CPP */

