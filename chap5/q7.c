#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

int main() {
    int rc = fork();
    if(rc<0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if(rc == 0) {
        printf("child! %d\n", getpid());
        
        close(STDOUT_FILENO);
        printf("hello world!\n");
    } else {
        printf("parent! %d\n", getpid());
        
        
    }
    return 0;
}