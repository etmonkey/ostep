#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

int main() {
    pid_t rc = fork();
    if(rc<0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if(rc == 0) {
        printf("child! %d\n", getpid());
        
        __pid_t i = wait(NULL);
        if (i == -1) {
            printf("waitpid failed: %s\n", strerror(errno));
            // 输出: waitpid failed: No child processes
            printf("errno = %d (ECHILD)\n", errno);
        }
    } else {
        printf("parent! %d\n", getpid());
        
        __pid_t i = waitpid(rc, NULL, 0);
        printf("wait return: %d\n", i);
    }
    return 0;
}