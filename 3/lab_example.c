#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/file.>
#include <unistd.h>
#include <errno.h>
#include <signal.h>

int main() {
    /* block all signals before the fork */


    /* open a log file */

    /* sigaction */

    /* setup signal handler before fork */

    /* register the user defined signal handle */

    cpid = fork()

    if {
        /* error handling of creating child process */
    }
    else if {
        /* CHILD process */
        /* setup mask to be used */

        write("Go CSUB")

        write("Roadrunners!")

        exit()
    }
    else {
        /* PARENT process */

        /* send signals to child */
        kill(SIGTERM)
        kill(SIGUSR1)

        /* wait and harvest exit code */


        /* print exit reason */
        if (child terminated by signal) {
        } else {
            child exited normall
        }
    }
 }
