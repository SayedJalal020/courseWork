#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/file.h>
#include <unistd.h>     /*POSIX API*/
#include <sys/wait.h>




# define fib function outside of main
int fib(int n) {
    if (n<2) return n;
    return fib(n-1) + fib(n-2);
}

int main (int argc, char *argv[]) {
    /* define some variables below */
    
    /* handle usage/usage statement */
    if () {} else {}
    
    /* parent's pid */
    grab parents id

    /* fork() */
    call fork()

    /* CHILD */
    if (`something` == 0) {
        some code here
    }
    /* PARENT */
    else {
        some code here
    }

}
