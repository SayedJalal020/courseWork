#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

int main(void) {
  pid_t pid = fork();
  if (pid < 0) { perror("fork"); return 1; }
  if (pid == 0) {
    // child
    printf("child: pid=%d (parent=%d)\n", getpid(), getppid());
    _exit(0);
  } else {
    // parent
    int status;
   pid_t w = wait(&status);
    if (w > 0 && WIFEXITED(status)) {
      printf("parent: child %d exited with %d\n", w, WEXITSTATUS(status));
    }
  }
  return 0;
}
