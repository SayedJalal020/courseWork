#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/file.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/icp.h>
#include <sys/shm.h>


#define BUFSIZE 256

int main(){
    char buffer[BUFSIZE+4];
    
    // get ipc key
    //
    //
    key_t ipckey = ftok("foo", 17)
    if (ipckey < 0) {
        perror("IPC ftok: ");
        exit(EXIT_FAILURE);
    }
    
    // shared mem segment
    // attach to shared mem segment
    int shmid = shmget(ipckey, sizeof(int), IPC_CREAT | 0666);
    // error handling?
    if (shmid < 0) {
        perror("IPC shmget: ");
        exit(EXIT_FAILURE);
    }

    // *pointer
    // error handling?
    int *shared_address = shmat(shmid, (void *),0,0);
    if (shared_address < 0) {
        perror("IPC shmat: ");
        exit(EXIT_FAILURE);
    }

    printf("pointer variable address %p\n", &shared_address);
    printf("shared memory address   %p\n", shared_address);


    // open log file
    int logfd = open("log", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (logfd < 0) {
        perror("open file: ");
        exit(EXIT_FAILURE);
    }



    pid_t cpid = fork()

    if (cpid < 0) {
        perror("fork: ");
        exit(EXIT_FAILURE);
    } else if (cpid == 0) {
        // child     
        
        while (*shared_address == 0) {
           // usleep(4250);
        }
        
        // write to log
        memset(buffer, 0, BUFSIZE); //clearing buffer
        //
        //
        close(logfd);


        // detach from shared mem segment
        shmdt(shared);
        exit(EXIT_SUCCESS);
    
    } else {
        // parent
        int number;
        
        memset(buffer, 0, BUFSIZE);
        strcpy(buffer, "Enter an integer: ");
        write(1, buffer, strlen(buffer));
        
        // 

        // modify shared memory
        *shared_address = number;   

        // parent waits to reap childs exit code
        wait(&status);

        if (WIFSIGNALED(status)) {
            printf("Child terminated by signal %d\n", WTERMSIGN(status));
        } else {
            printf("Child exited with exit code %d\n", WEXITSTATUS(status));
        }

        
        // parent removes ipc objects
        shmdt(shared);
        shmctl(shmid, IPC_RMID, 0);
    }
    exit(EXIT_SUCCESS);
 }
