#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main() {
    int rc = fork();
    if(rc<0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if(rc == 0) {
        printf("child!\n");
        char *args[] = {"ls", "-l", "-a", "/home/hey", NULL};
        execv("/bin/ls", args);
    } else {
        printf("parent!\n");
        wait(NULL);
    }
    return 0;
}