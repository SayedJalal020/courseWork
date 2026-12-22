/* row_reduce_thr.c

       $ gcc row_reduce_thr.c -lm -lpthread -o row_reduce_thr
		 
             or
   
       $ make row_reduce_thr
		   $ make clean
       $ time ./row_reduce_thr 8    # use all 8 cpus

    this program is a MULTI-THREADED version of row_reduce.c (which comes
		from doing "grep -v CPP row_reduce.cpp > row_reduce.c"). 
		It has performance enhancements over row_reduce.c by making
		more use of inline code and, more importantly, by 
		multi-threading. Multi-threading allows significant 
		parallelization by moving row reduction computations and 
		(if OPT_PIVOT is defined) pivot row computations into the 
		auxilliary threads. Program invocation is via:

		  row_reduce_thr [ 1 - 8 ] [ dontsolve ]

		where the second token is the number of auxilliary threads
		you want to use (hopefully, each will get its own cpu, if
		the system is lightly loaded). If the third token is
		"dontsolve" then all of the thread overhead, communication,
		syncronization, and pivot row computations will be done
		BUT NO row reduction computations will be done. This can be
		timed to give an idea of the overhead of POSIX threading.

		The program takes a (complex) matrix of size ROWS x ROWS+1 
		(such as one might use in solving the matrix/vector equation 
		AX = Y):

		x_0	x_1	x_2	x_3 ...			y

		1.0	0.0	0.0	0.0			0.0
		0.0	1.0	0.0	0.0			1.0
		0.0	0.0	1.0	0.0			2.0
		...						...
		0.0	0.0	0.0	0.0 ...			ROWS-1

		whose solution is x_k = k for k = 0, 1, 2, ... , ROWS-1,
		scrambles it using random elementary row operations, 
		(re)normalizes it, and then solves the system using Gaussian 
		elimination, again with elementary row operations. It is 
		simply a test of a computation-bound program (very little 
		I/O is done). If you want to see the full operational
		details as the program runs, compile with "-DDEBUG" but
		NOTE that this will generate LOTS of output to stderr.

		Do C-compilation (with optimization and pthread libs):
		
		  gcc -g -lpthread -lm -O2 row_reduce_thr.c -o row_reduce_thr

		You can do this compilation using the Makefile and
		the command

		  make row_reduce_thr
		  make clean

		The program structure is of one main() thread with 1 - 8 
		auxilliary threads. The main() thread loops in a critical
		region (using done_mutex, done_signal, pthread_cond_wait()),
		relying upon the function find_pivot_row() to compute the 
		next pivot row:
 	                         pthread_mutex_unlock
	            done_mutex      wait_mutex[ ]     pthread_cond_wait
	main()----------*-----*---*-----*-------------------->*-------------
	                      |   ^ find_pivot_row()          |
                              |                               |
	                       <------------------------------

 i = 0, 1, .. (num_cpus-1)
	                         pthread_mutex_lock    last thread calls
     i-th aux. thread               wait_mutex[i]      pthread_cond_signal
 	reduce_rows() ------------------*---*---------------->*------
	                                |   ^ reduce rows     |
	                                | inline and compute  |
	                                | some pivot metrics  |
 	                                 <--------------------

		Each auxilliary thread, reduce_rows(), waits with 
		pthread_mutex_lock(&wait_mutex) until the pivot row is
		ready and wait_mutex has been released by main(). If there
		are num_cpus auxilliary threads, each processes 1/num_cpus
		of the matrix, reducing the rows INLINE (not by calling
		elem_row_operation()) for speed, the last thread finishing 
		then calling pthread_cond_signal() to alert main() that it
		can start working on the next pivot row.

		It the matrix is large enough, and enough threads are running
		on different cpus, there will be times when the main memory 
		bus is SATURATED with memwrite transactions from the auxiliary 
		threads; this will reveal itself by large increases in
		"user time" but very little gain in "wall clock" time (as
		measured by "/usr/bin/time -v").

		Compare size of the executable as well as VSZ and RSS.
		Check the memory map with "pmap -x {PID of process}". 
		Time the program with (different numbers of auxilliary
		threads) via:

		  /usr/bin/time [ -p | -v ] { commandline }

							Marc Thomas */

				/* C I/O */
#include <stdio.h>		/* K&R C stream I/O  */
#include <stdlib.h>		/* ANSI C stream I/O  */
#include <unistd.h>		/* standard Unix functions */
#include <math.h>		/* math functions */
#include <time.h>		/* needed for time() and random seed */
#include <errno.h>		/* for perror() */
#include <pthread.h>		/* for POSIX threads */
#include <string.h>     /* strncmp function */

#define	ADD_NICE   0	/* change to 19 to reduce priority (positive numbers 
                         have lower priority) to be NICE to other users */
#define	ROWS	 1024	/* control the algorithm complexity. if you want
			to see the workings of the program set ROWS to a
			small number, like 8, and compile with "-DDEBUG" */
#define TOLERANCE 0.005 /* set tolerance for comparison of final
			solution of the linear system to theoretical */
#define OPT_TOL 0.00005	/* tolerance for OPT_PIVOT code TESTING */
#define SPOWER	1.20	/* this adjusts how much "scrambling" of the
			original matrix is done. As one increases SPOWER
			to larger values (e.g. try 1.47-1.50) roundoff and
			underflow errors start to occur */
#define MAX_CPUS  8	/* maximum number of cpus available */
#define OPT_PIVOT 1	/* set this if you want to do further optimization
			by having the threads compute the metrics for
			the ell-2 pivot point algorithm. this will cut down
			contention for memwrites considerably. */

			/* C: define a complex number as a STRUCT */
struct	_complex{
	double	real;
	double	imag;
};
			/* make "complex" a typedef for "struct _complex" 
			so that we just have to type "complex" -- note that 
			this is NOT possible with the pre-processor 
			operation #define (why?) */
typedef struct _complex complex;
			/* define some useful C-preprocessor macros
			for norm, norm_squared, mult, inversion, etc. */
#define	complex_norm(x)		\
		sqrt(((x).real * (x).real) + ((x).imag * (x).imag))
#define	complex_norm_2(x)	\
		    (((x).real * (x).real) + ((x).imag * (x).imag))
			/* in the next macro t is a temporary double, x, 
			y, and z are complex, and z = x * y.  the 
			temporary t is NEEDED if z = x or z = y */
#define	complex_mult(t,z,x,y)	\
		t = ((x).real * (y).real) - ((x).imag * (y).imag); \
		(z).imag = ((x).real * (y).imag) + ((x).imag * (y).real); \
		(z).real = t; 
			/* we will implement a matrix as an array of
			ROWS pointers to complex vectors of dimension
			ROWS+1. this will make it EASY to swap rows:

		matrix[0] ->      { 1.0, 0.0, 0.0, ... , 0.0 }
		matrix[1] ->      { 0.0, 1.0, 0.0, ... , 1.0 }
		matrix[2] ->      { 0.0, 0.0, 1.0, ... , 2.0 }
		...
		matrix[ROWS-1] -> { 0.0, 0.0, 0.0, ... , ROWS-1 }
								 
			note that the same definition works for C or C++ .

		the pointers in matrix[] are really "volatile" but this 
		specification doesn't seem to be needed with gcc, probably
		due to the occurence of matrix in pthread-critical regions */
complex *matrix[ROWS];

				/* global thread variables */
int	dont_solve = 0;		/* default is to solve system. if this flag
				is set then everything will be done with the
				exception of the actual row reduction 
				computations.  this can be used to get some 
				idea of the "baseline" time for solving the
				system of equations */
int	pivot_row = -1;		/* current pivot row as computed by the
				   main() thread */

struct	_th_args {		/* user defined thread arguments */
	int	mode;		/* work on rows mod(num_cpus) */
	int	cpus;		/* number of cpus (threads) */
} th_args[MAX_CPUS];

#if defined(OPT_PIVOT)
				/* add some arrays to store metrics for
				the ell-2 pivot row computation, thus saving
				find_pivot_row_2() from having to read EVERY
				entry of the matix. as above these are
				really "volatile" */
int	kth_var_set[ROWS];	/* set if kth_var_2 has been computed */
double	kth_var_2[ROWS]; 	/* norm squared of (next) kth element */
int	kth_rest_set[ROWS];	/* set if kth_rest_2 has been computed */
double	kth_rest_2[ROWS];	/* norm squared of entire rest of row */
#endif
	
pid_t	main_pid;		/* main() PROCESS id */
pthread_t	main_threadid;	/* main() THREAD id */
pthread_t	mult_thread[MAX_CPUS];	/* auxilliary thread id */
pthread_attr_t	attr_thread[MAX_CPUS];	/* thread attributes */

				/* a thread will wait for the pivot row.. */
pthread_mutex_t	wait_mutex[MAX_CPUS];	/* since a mutex is already an
				   array, we will have to unlock these
				   with pthread_mutex_unlock() rather
				   than using PTHREAD_MUTEX_INITIALIZER */

int	threads_done = -1;	/* threads don't necessarily finish in
				order, so they count as they finish, BUT
				a shared global variable needs to be
				protected by a mutex and we will use
				the done mutex for this, which is shared
				with main() and pthread_cond_wait(). 
				NOTE: there is a race condition in that
				all threads might beat main() and send 
	
				pthread_cond_signal() -> pthread_cond_wait()

				before main() is in pthread_cond_wait().
				this is prevented by main() starting with 
				done_mutex locked (see below) before the
				critical region */
pthread_mutex_t done_mutex = PTHREAD_MUTEX_INITIALIZER;	/* unlocked */
pthread_cond_t	done_signal = PTHREAD_COND_INITIALIZER;	/* not yet sent */

				/* the POSIX thread(s) */
void *reduce_rows(void *arg);

				/* C/C++ function prototypes */
void print_matrix(complex *mt[]);
void renorm_matrix(complex *mt[], double scale);
void elem_row_oper(complex *mt[], int s, int d, complex z);
void scale_row_oper(complex *mt[], int s, complex z);
void find_max_min(complex *mt[], double *max, double *min);
int  find_pivot_row_2(complex *mt[], int kth_var);
int  find_pivot_row_1(complex *mt[], int kth_var);

/* -------------------------------------------------------------------- */

int main(int argc, char *argv[], char *envp[])
	{
	int	i, j, k, src_row, dest_row, pivot, flag, num_cpus, ret;
	char	letter;
	int	*intptr;	/* for thread return value */
	double	norm, norm_squared, min_norm, max_norm;
	complex	lambda, lambda_inverse, tempc;
	complex *tmpptr;
				/* parse command line and check for the
				number of CPU's */
	num_cpus = 1;
	if (argc >= 2 ) 
		{
		letter = *argv[1];
		switch (letter) {
		  case '1':	num_cpus = 1;
				break;
		  case '2':	num_cpus = 2;
				break;
		  case '3':	num_cpus = 3;
				break;
		  case '4':	num_cpus = 4;
				break;
		  case '5':	num_cpus = 5;
				break;
		  case '6':	num_cpus = 6;
				break;
		  case '7':	num_cpus = 7;
				break;
		  case '8':	num_cpus = 8;
				break;

		  default:	fprintf(stderr,
		    "\n invalid number of cpus=\'%c\'.. terminating.\n\n",
				letter);
				exit(-1);
		  }  /* end of switch */
		}
	fprintf(stderr, "\n using %d cpus ..", num_cpus);
	if (argc >= 3 ) 
		{
		if (strncmp("dontsolve", argv[2], 9) == 0)
			{
			dont_solve = 1;
			fprintf(stderr, 
		  "\n no solution.. framework and overhead, no memwrites..");
			}
		}
	if (nice(ADD_NICE) < 0)		/* reduce our priority */
		{
		perror("nice: ");
		exit(-1);
		}
				/* unlock the array wait_mutex[] */
	for (i = 0 ; i < MAX_CPUS ; i++)
		{
		ret = pthread_mutex_unlock(&wait_mutex[i]);
		if (ret < 0)
			{
			perror("pthread_mutex_lock: wait: ");
			exit(-1);
			}
		}

#if defined(OPT_PIVOT)		/* initialize OPT_PIVOT arrays */
	for (i = 0 ; i < ROWS ; i++)
		{
		kth_var_set[i] = 0;	/* not set yet */
		kth_rest_set[i] = 0;	/* not set yet */
		}
#endif

	srand(time(0));		/* randomize the seed by calling
				   time() with a NULL pointer */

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
	print_matrix(matrix);	/* show starting matrix */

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
		while (dest_row == src_row)	/* make different */
			{
			dest_row = rand() % ROWS;
			}
again:						/* first pick two random
					reals between +/- cuberoot(2.0), which
					is approx. 1.2 and normalize. */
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
#if defined(DEBUG)			/* *** DIAGNOSTIC *** */
		if (lambda.imag < 0.0)
		  fprintf(stderr, 
 "\n   src_row=%4d dest_row=%4d lambda=%5.2f %5.2fi norm=%5.2f",
	  src_row, dest_row, lambda.real, lambda.imag, norm);
		else
		  fprintf(stderr, 
 "\n   src_row=%4d dest_row=%4d lambda=%5.2f+%5.2fi norm=%5.2f",
	  src_row, dest_row, lambda.real, lambda.imag, norm);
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
	print_matrix(matrix);	*/

				/* RENORM matrix so that each complex entry 
				is less than 100.0 in norm */
	fprintf(stderr, "\n renorming %d X %d matrix ... ",
		ROWS, ROWS+1);
	renorm_matrix(matrix, max_norm/99.99);
						/* check the norm (again) */
	find_max_min(matrix, &max_norm, &min_norm);
	fprintf(stderr, "\n ... min_norm=%.2f max_norm=%.2f ",
			min_norm, max_norm);	
	print_matrix(matrix);	/* show scrambled and renormed matrix */

				/* LOCK wait_mutexes before thread
				creation */
	for (i = 0 ; i < num_cpus ; i++)
		pthread_mutex_lock(&wait_mutex[i]);

				/* initialize thread attributes */
	for (i = 0 ; i < num_cpus ; i++)
		pthread_attr_init(&attr_thread[i]);

				/* CREATE numcpu auxilliary POSIX threads */
	for (i = 0 ; i < num_cpus ; i++) 
		{
		th_args[i].mode = i;	/* for i-th rows (mod num_cpus) */
		th_args[i].cpus = num_cpus;
		ret = pthread_create(&mult_thread[i], 
				(pthread_attr_t *)&attr_thread[i], 
				reduce_rows, (void *)&th_args[i]);
		if (ret != 0)
			{
			fprintf(stderr, 
		  "\n\nmain: *** %d-th pthread_create() failed ***\n\n", i);
			perror("pthread_create: ");
			exit(-1);
			}
		}  /* end of for (i = 0 ; i < num_cpus ; i++) */
	  
				/* start GAUSSIAN elimination by row 
				reduction */
	fprintf(stderr, "\n starting row reduction of %d X %d matrix ... ",
		ROWS, ROWS+1);

	pthread_mutex_lock(&done_mutex);	/* lock done_mutex BEFORE
				we start using condition signals and main()
				enters pthread_cond_wait().  this is VERY 
				important as it starts the critical region */
	for (k = 0 ; k < ROWS ; k++) 		/* work on x_k column */
		{
						/* show progress */
		if ( (k > 0) && ((k % 100) == 0) )
			fprintf(stderr,
				"\n ... on row %4d of %d X %d matrix ... ",
				k, ROWS, ROWS+1);

						/* find the kth-pivot row 
					using ell-2 norms */
		pivot = find_pivot_row_2(matrix, k);  

						/* swap rows k and pivot */
		tmpptr = matrix[k];
		matrix[k] = matrix[pivot];
		matrix[pivot] = tmpptr;

#if defined(DEBUG)			/* *** DIAGNOSTIC *** */
		fprintf(stderr, 
		  "\n   pivot row=%d, swapping rows %d and %d ... ",
			pivot, k, pivot);
		print_matrix(matrix);	/* show matrix reduction in progress */
#endif
		lambda.real = matrix[k][k].real;
		lambda.imag = matrix[k][k].imag;
						/* macro for norm squared */
		norm_squared = complex_norm_2(lambda);
		if ( norm_squared == 0.0)	/* insurance */
			{
			fprintf(stderr,
			  "\n *** main: fatal error, norm zero at k=%d", k);
			exit(-1);
			}
						/* the reciprocal of the
					complex number a + bi is 
					a/(a*a + b*b) - b/(a*a + b*b) */
		lambda_inverse.real = lambda.real/norm_squared;	
		lambda_inverse.imag = -lambda.imag/norm_squared;
#if defined(DEBUG)			/* *** DIAGNOSTIC *** */
		fprintf(stderr,
	  "\n   lambda=%9.6f+%9.6f lambda_inverse=%8.2f+%8.2f",
		  lambda.real, lambda.imag, 
		  lambda_inverse.real, lambda_inverse.imag);
#endif
						/* scale the kth row so that
					its kth entry is 1.0 */
		scale_row_oper(matrix, k, lambda_inverse);

		pivot_row = k;			/* set global pivot_row */
		threads_done = 0;		/* no thread done yet */

				/* unlock wait_mutexes so that threads can
				process the (new) pivot row */
		for (i = 0 ; i < num_cpus ; i++)
			pthread_mutex_unlock(&wait_mutex[i]);

				/* unlock the done_mutex and wait for 
				condition signal from final thread when it
				is done with the pivot row.
				NOTE: the call pthread_cond_wait() releases 
				the mutex on entry, and, on return, takes 
				the mutex back. this handles the problem
				of the threads finishing a pivot row too
				soon and sending the condition signal
				before we get to pthread_cond_wait(). this
				call works very similar to sigsuspend(). */ 
		while (threads_done < num_cpus)
			pthread_cond_wait(&done_signal, &done_mutex);

#if defined(DEBUG)			/* *** DIAGNOSTIC *** */
		print_matrix(matrix);	/* show matrix reduction in progress */
#endif
		}  /* end of for (k = 0.. */
	pivot_row = ROWS;	/* global now shows we are done */
				/* unlock one more time */
	for (i = 0 ; i < num_cpus ; i++)
		pthread_mutex_unlock(&wait_mutex[i]);

				/* wait for each thread to finish */
	for (i = 0 ; i < num_cpus ; i++)
		{
	  	pthread_join(mult_thread[i], (void **)&intptr);
		if (intptr != (int *)NULL)
			fprintf(stderr,
 	  	  "\n..reduce_row(mode=%d) returned %d from pthread_join", 
		  		i, *intptr);  
		}  /* end of for (i = 0.. */

	print_matrix(matrix);	/* show computed solution matrix */

				/* CHECK solution computed above to 
				theoretical solution: x_k = k */
	if (dont_solve)
		goto done;	/* don't check solution because there is 
				NONE */
	fprintf(stderr, "\n checking solution of %d X %d linear system ... ",
		ROWS, ROWS+1);
	flag = 0;
	for (k = 0 ; k < ROWS ; k++) 		/* check x_k value */
		{
						/* the exact solution of
					the linear system is: x_k = k */
		tempc.real = matrix[k][ROWS].real - (double)k;
		tempc.imag = matrix[k][ROWS].imag - 0.0; 
						/* macro for norm squared */
		norm_squared = complex_norm_2(tempc);
		if (norm_squared > TOLERANCE)
			{
				/* show any discrepancies */
			flag = 1;
			if (matrix[k][ROWS].imag < 0.0)
				fprintf(stderr,
 "\n   actual solution (%8.3f) differs from computed (%8.3f %8.3fi)",
	(double)k, matrix[k][ROWS].real, matrix[k][ROWS].imag);
			else
				fprintf(stderr,
 "\n   actual solution (%8.3f) differs from computed (%8.3f+%8.3fi)",
	(double)k, matrix[k][ROWS].real, matrix[k][ROWS].imag);
			}
		}  /* end of for (k = 0.. */
	if (flag == 0)
		fprintf(stderr, "\n solution is valid.");
done:
	fprintf(stderr, "\n\n");	/* space a few lines at end */
	return(0);
	}  /* end of main */

/* -------------------------------------------------------------------- */

int	thread_ret[MAX_CPUS] = {-1};	/* global: so we need a copy 
				   	   for EACH instantiation */

void *reduce_rows(void *arg)
		/* This thread reduces the rows which are assigned
	to it, first waiting on wait_mutex[] to get the pivot row,
	and then sending a POSIX condition signal when done with
	the pivot row. The rows that are assigned to are are those
	whose number is congruent to matmode (mod numcpus). It continues 
	processing until pivot_row == ROWS */
	{
	int	matmode, numcpus, subinterval, from, to;
	register int	i, j, k;	/* keep in registers */
	double	norm_squared, tempr, tempi, ell2_row;
	complex	tempc;
	struct	_th_args *thargptr;
	complex	pvrow[ROWS + 1];	/* our private copy of the
					pivot row */

			/* get arguments passed to us and print message */
	thargptr = (struct _th_args *)arg;
	matmode = thargptr->mode;
	numcpus = thargptr->cpus;
	fprintf(stderr,
  		"\n..reduce_rows() instantiating matmode=%d cpus=%d", 
			matmode, numcpus);

					/* compute from and to */
	subinterval = ROWS/numcpus;
	from = subinterval * matmode;
	to = (subinterval * (matmode + 1)) - 1;
	if (matmode == (numcpus - 1))
		to = ROWS - 1;		/* give last thread left over rows */

			/* wait for lock on wait_mutex for pivot row */
	pthread_mutex_lock(&wait_mutex[matmode]); 
	while (pivot_row < ROWS)
		{
						/* zero out pivot_row entry 
				in other rows (0 to ROWS-1) but ONLY for the 
				rows assigned to us. there are three cases:

				 1. i = row number = k (pivot row), continue
				 2. matrix[i][k] is already 0.0, continue
				 3. computation is necessary to zero entry. */
		k = pivot_row;
						/* make private copy of
				pivot row to reduce memory contention */
		for (j = 0 ; j <= ROWS ; j++)
			{
			pvrow[j].real =  matrix[k][j].real;
			pvrow[j].imag =  matrix[k][j].imag;
			}
						/* from now on matmode is
				assigned rows from and to as computed above. 
				this probably doesn't produce much better 
				data locality due to our implementation of 
				the matrix as pointers to rows. execution 
				times are about the same. */
/* *** OLD ***
		for (i = matmode ; i < ROWS ; i = i + numcpus) */

		for (i = from ; i <= to ; i++)
			{ 
			if (dont_solve)
				goto rowops_done; 	/* baseline */

			if (i == k)
				{
#if defined(OPT_PIVOT)
				kth_var_set[i] = 0;	/* no ell-2 metrics */
				kth_rest_set[i] = 0;
#endif
				continue;	/* this is the pivot row */
				}

			tempc.real = matrix[i][k].real;
			tempc.imag = matrix[i][k].imag;
						/* macro for norm squared */
			norm_squared = complex_norm_2(tempc);
			if (norm_squared == 0.0)
				{
#if defined(OPT_PIVOT)
				kth_var_set[i] = 0;	/* no ell-2 metrics */
				kth_rest_set[i] = 0;
#endif
				continue;	/* nothing to do.. */ 
				}
						/* ..otherwise add minus 
				tempc times k-th row to i-th row */
			tempc.real = -tempc.real;
			tempc.imag = -tempc.imag;

						/* we NOW run elem_row_oper()
				in-line in each thread for speed of exec. this
				allows us to cut down the number of operations
				because all entries before kth column should 
				be zero already in the pivot row */
/* *** OLD ***
		  for (j = 0 ; j <= ROWS ; j++)	   process all entries */

#if defined(OPT_PIVOT)
		  ell2_row = 0.0;		/* initialize ell-2 row */
#endif
		  for (j = k ; j <= ROWS ; j++)	/* process necessary entries */
			  {
					/* use temp so that we don't change 
				.real until .imag has been computed */
		  	  tempr = matrix[i][j].real + 
					(tempc.real * pvrow[j].real -
					 tempc.imag * pvrow[j].imag);

		  			/* here is where a real multithread
				potential BOTTLENECK is. with more than 4 
				threads, there can be TOO MUCH contention
				for memory writes */
			
			  tempi = matrix[i][j].imag + 
					(tempc.imag * pvrow[j].real +
					 tempc.real * pvrow[j].imag);
			  matrix[i][j].imag = tempi;
			  matrix[i][j].real = tempr; 
#if defined(OPT_PIVOT)
			  if ( (j >= (k + 1)) && (j < ROWS) )
				{
				ell2_row = ell2_row + (tempr * tempr) +
						(tempi * tempi);
				}
			  if ( (j == (k + 1)) && (j < ROWS) )
				{
				kth_var_set[i] = 1;
				kth_var_2[i] = (tempr * tempr) +
						(tempi * tempi); 
				}
#endif
			  }  /* end of for (j = k.. */
#if defined(OPT_PIVOT)
		  	kth_rest_set[i] = 1;
			kth_rest_2[i] = ell2_row;
#endif
			}  /* end of for (i = matmode, from.. */
rowops_done:
			/* add to the count of threads done and check to
			see if we are the LAST thread finishing. If so,
			give the condition signal to main() 
			NOTE: that main has locked the done_mutex until
			it enters pthread_cond_wait() so if we win the
			race we can't send the condition signal until
			main() is ready in pthread_cond_wait() */
		pthread_mutex_lock(&done_mutex); 
		threads_done++;
		if (threads_done == numcpus)
			{
			/* condition signal main() thread when done with 
			   pivot row */
#if defined(DEBUG)			/* *** DIAGNOSTIC *** */
			fprintf(stderr, 
		"\n..reduce_rows() matmode=%d k=%d i=%d sending signal",
					matmode, k , i);
#endif
			pthread_cond_signal(&done_signal);
			}
		pthread_mutex_unlock(&done_mutex); 

#if defined(DEBUG)			/* *** DIAGNOSTIC *** */
		fprintf(stderr, "\n..reduce_rows() matmode=%d k=%d i=%d", 
			matmode, k, i);
#endif
			/* wait for lock on wait_mutex for (new) pivot row */
		pthread_mutex_lock(&wait_mutex[matmode]); 
		}  /* end of while (pivot_row < ROWS) */

	if (dont_solve)	
		thread_ret[matmode] = -1;	/* no computations done */
	else
		thread_ret[matmode] = 0;	/* finished ok */
	return((void *)&thread_ret[matmode]);
	}  /* end of reduce rows */

/* -------------------------------------------------------------------- */

#define	MAX_SIZE 4	/* we only have room for 4 x 5 */

void print_matrix(complex *mt[])
		/* this function takes a ROWS X ROWS+1 matrix and prints
	only the upper left corner of the together with the y-values (last 
	column) to standard error. */
	{
	int	i, j, max_size;

	if (ROWS > MAX_SIZE) 
		max_size = MAX_SIZE;  
	else
		max_size = ROWS;

	for (i = 0 ; i < max_size ; i++)
		{
		fprintf(stderr, "\n");			/* newline */
		for (j = 0 ; j < max_size ; j++)
			{
			if (mt[i][j].imag < 0.0)
				fprintf(stderr, "%6.2f %6.2fi ", 
				  mt[i][j].real, mt[i][j].imag);
			else
				fprintf(stderr, "%6.2f+%6.2fi ", 
				  mt[i][j].real, mt[i][j].imag);
			}  /* end of for (j = 0.. */
						/* add y-value at end */
		if (mt[i][ROWS].imag < 0.0)
			fprintf(stderr, "  %6.2f %6.2fi", 
			  mt[i][ROWS].real, mt[i][ROWS].imag);
		else
			fprintf(stderr, "  %6.2f+%6.2fi", 
			  mt[i][ROWS].real, mt[i][ROWS].imag);
		}  /* end of for (i = 0.. */
	return;
	}  /* end of print_matrix */	

/* -------------------------------------------------------------------- */

void renorm_matrix(complex *mt[], double scale)
		/* this function takes a ROWS X ROWS+1 matrix and
	a scale factor and divides each complex entry by the scale factor */
	{
	int	i, j;
					/* insurance */
	if (scale < 0.0)
		{
		fprintf(stderr, 
		  "\n *** renorm_matrix: fatal error scalel=%f.2 *** \n",
			scale);
		return;
		}
	for (i = 0 ; i < ROWS ; i++)	/* run through all entries */
		{
		for (j = 0 ; j <= ROWS ; j++)
			{
			mt[i][j].real = (mt[i][j].real)/scale;
			mt[i][j].imag = (mt[i][j].imag)/scale;
			}  /* end of for (j = 0.. */
		}  /* end of for (i = 0.. */
	return;
	}  /* end of renorm_matrix */

/* -------------------------------------------------------------------- */

void elem_row_oper(complex *mt[], int s, int d, complex z)
		/* this function takes a ROWS X ROWS+1 matrix and adds
	z*(row s) to (row d) */
	{
	int	j;
	double	temp;			/* don't change .real until .imag
					has been computed */
					/* insurance */
	if ( (s < 0) || (s >= ROWS) || (d < 0) || (d >= ROWS) )
		{
		fprintf(stderr, 
		  "\n *** elem_row_operation: fatal error s=%d d=%d ***\n",
			s, d);
		return;
		}
	for (j = 0 ; j <= ROWS ; j++)	/* run through all entries */
		{
		temp = mt[d][j].real + (z.real * mt[s][j].real -
					z.imag * mt[s][j].imag);
		mt[d][j].imag = mt[d][j].imag + (z.imag * mt[s][j].real +
					z.real * mt[s][j].imag);
		mt[d][j].real = temp; 
		}  /* end of for (j = 0.. */
	return;
	}  /* end of elem_row_oper */

/* -------------------------------------------------------------------- */

void scale_row_oper(complex *mt[], int s, complex z)
		/* this function takes a ROWS X ROWS+1 matrix and
	multiples row s by the scale factor z */
	{
	int	j;
	double	temp;			/* don't change .real until .imag
					has been computed */

	for (j = 0 ; j <= ROWS ; j++)	/* run through all entries */
		{
					/* macro: mt[s][j] = mt[s][j] * z */
		complex_mult(temp,mt[s][j],mt[s][j],z)
		}  /* end of for (j = 0.. */

	return;
	}  /* end of scale_row_oper */

/* -------------------------------------------------------------------- */

void find_max_min(complex *mt[], double *max, double *min)
		/* this function takes a ROWS X ROWS+1 matrix, computes
	the norm of each complex entry, and returns the largest and
	the smallest norm */
	{
	int	i, j;
	double	norm, l_norm, s_norm;

	s_norm = 99999999.0;
	l_norm = 0.0;
	for (i = 0 ; i < ROWS ; i++)
		{
		for (j = 0 ; j <= ROWS ; j++)
			{
						/* macro for norm */
			norm = complex_norm(mt[i][j]);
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

int  find_pivot_row_2(complex *mt[], int kth_var)
		/* this function takes a ROWS X ROWS+1 matrix, a k-th
	variable (0 <= k < ROWS), and finds the best row (chosen from
	k, k+1, ..., ROWS-1) to use as the pivot row. it is ASSUMED, of 
	course, that the upper left sub-matrix for j = 0, 1, ..., k-1 has 
	already been reduced to the identity matrix and that entries below 
	this sub matrix are zero, for example, if k = 3, we might have:

		x_0	x_1	x_2	x_3 ...			y

		1.0	0.0	0.0	3.4			1.1
		0.0	1.0	0.0	3.1			1.2
		0.0	0.0	1.0	0.3			2.7
		0.0	0.0	0.0	4.3			0.4
		...
		0.0	0.0	0.0	6.1			0.0
		0.0	0.0	0.0	7.3			1.2 

	The choice of row involves looking at the row where the ratio of 
	ell-2 mass in the kth column compared to the ell-2 mass of the row 
	is largest. this will be adequate, although it is not optimal. */
	{
	int	i, j, best, start;
	double	norm_squared, best_ratio, ell2_ratio, ell2_row;
					/* insurance */
	if ( (kth_var < 0) || (kth_var >= ROWS) )
		{
		fprintf(stderr, 
		  "\n *** find_pivot_row_2: fatal error kth_var=%d  ***\n",
			kth_var);
		return(kth_var);
		}
	best = -1;
	best_ratio = 0.0;
	if (dont_solve)
		start = 0;	/* otherwise we may get norms of zero */
	else
		start = kth_var;
	for (i = start ; i < ROWS ; i++)		/* row */
		{
				/* get ell-2 norm metrics, either from
				what thread computed or, if necessary, 
				compute them ourselves */
#if defined(OPT_PIVOT)

		if (kth_rest_set[i] == 1)	/* thread computed it */
			{
/* *** TESTING PHASE ***
			if ( fabs(ell2_row - kth_rest_2[i]) > OPT_TOL )
				{
				fprintf(stderr,
 "\n *** find_pivot_row_2: error row=%d ell2_row=%e kth_rest_2[%d]=%e ***\n",
		 		i, ell2_row, i, kth_rest_2[i]);  
				} */
			ell2_row = kth_rest_2[i];
			}
		else				/* compute it */
			{
			ell2_row = 0.0;
			for (j = kth_var ; j < ROWS ; j++)
				{
				ell2_row = ell2_row + complex_norm_2(mt[i][j]);
				}  
			if (ell2_row == 0.0)
				{
				if (dont_solve == 0)
					fprintf(stderr,
		  "\n *** find_pivot_row_2: fatal error zero row=%d ***\n",
					i);
				continue;	
				} 
			}

		if (kth_var_set[i] == 1)	/* thread computed it */
			{
/* *** TESTING PHASE ***
			if (norm_squared != kth_var_2[i]) 
				{
				fprintf(stderr,
 "\n *** find_pivot_row_2: error row=%d norm_2=%e kth_var_2[%d]=%e ***\n",
		 		i, norm_squared, i, kth_var_2[i]);  
				} */
			norm_squared = kth_var_2[i];
			}
		else				/* compute it */
			{
						/* macro for norm squared */
			norm_squared = complex_norm_2(mt[i][kth_var]); 
			}
#else
		ell2_row = 0.0;
		for (j = kth_var ; j < ROWS ; j++)
			{
						/* macro for norm squared */
			ell2_row = ell2_row + complex_norm_2(mt[i][j]);
			}  /* end of for (j = 0.. */
		if (ell2_row == 0.0)
			{
			if (dont_solve == 0)
				fprintf(stderr,
		  "\n *** find_pivot_row_2: fatal error zero row=%d ***\n",
				i);
			continue;		/* but, it SHOULDN'T happen */	
			}
						/* macro for norm squared */
		norm_squared = complex_norm_2(mt[i][kth_var]);
#endif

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
		  "\n *** find_pivot_row_2: fatal error best=%d  ***\n",
			best);
		return(kth_var);
		}
	return(best);
	}  /* end of find_pivot_row_2 */

/* -------------------------------------------------------------------- */

int  find_pivot_row_1(complex *mt[], int kth_var)
		/* this function takes a ROWS X ROWS+1 matrix, a k-th
	variable (0 <= k < ROWS), and finds the best row (chosen from
	k, k+1, ..., ROWS-1) to use as the pivot row. it is ASSUMED, of 
	course, that the upper left sub-matrix for j = 0, 1, ..., k-1 has 
	already been reduced to the identity matrix and that entries below 
	this sub matrix are zero, for example, if k = 3, we might have:

		x_0	x_1	x_2	x_3 ...			y

		1.0	0.0	0.0	3.4			1.1
		0.0	1.0	0.0	3.1			1.2
		0.0	0.0	1.0	0.3			2.7
		0.0	0.0	0.0	4.3			0.4
		...
		0.0	0.0	0.0	6.1			0.0
		0.0	0.0	0.0	7.3			1.2 

	The choice of row involves looking at the row where the ratio of 
	ell-1 mass in the kth column compared to the ell-1 mass of the row 
	is largest. this is SLOWER than find_pivot_row_2 (despite its
	seeming simplicity) due to the many comparisons, hence it is
	*** OBSOLETE *** and not used anymore in our code. */
	{
	int	i, j, best, start;
	double	norm, best_ratio, ell1_ratio, ell1_row;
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
	if (dont_solve)
		start = 0;	/* otherwise we may get norms of zero */
	else
		start = kth_var;
	for (i = start ; i < ROWS ; i++)		/* row */
		{
		ell1_row = 0.0;
		for (j = kth_var ; j < ROWS ; j++)
			{
			norm = 0.0;
			if (mt[i][j].real < 0.0)
				norm = norm - mt[i][j].real;
			else
				norm = norm + mt[i][j].real;
			if (mt[i][j].imag < 0.0)
				norm = norm - mt[i][j].imag;
			else
				norm = norm + mt[i][j].imag;
			ell1_row = ell1_row + norm;
			}  /* end of for (j = 0.. */
		if (ell1_row == 0.0)
			{
			if (dont_solve == 0)
				fprintf(stderr,
		  "\n *** find_pivot_point_1: fatal error zero row=%d ***\n",
				i);
			continue;		/* but, it shouldn't happen */	
			}
						/* macro for norm squared */
			norm = 0.0;
			if (mt[i][kth_var].real < 0.0)
				norm = norm - mt[i][kth_var].real;
			else
				norm = norm + mt[i][kth_var].real;
			if (mt[i][kth_var].imag < 0.0)
				norm = norm - mt[i][kth_var].imag;
			else
				norm = norm + mt[i][kth_var].imag;
		ell1_ratio = norm/ell1_row;
		if (ell1_ratio > best_ratio)
			{
			best_ratio = ell1_ratio;
			best = i;
			}
		}  /* end of for (i = 0.. */
	if ( (best < 0) || (best >= ROWS) )
		{
		fprintf(stderr, 
		  "\n *** find_pivot_row_1: fatal error best=%d  ***\n",
			best);
		return(kth_var);
		}
	return(best);
	}  /* end of find_pivot_row_1 */
