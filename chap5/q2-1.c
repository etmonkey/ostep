#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<fcntl.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

int main() {
    int fd = open("./q2-1.txt", O_WRONLY | O_CREAT | O_TRUNC, S_IRWXU);
    if (fd == -1) {
        perror("open failed");  // 打印系统错误信息
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < 3; i++) {
        pid_t rc = fork();
        if(rc<0) {
            fprintf(stderr, "fork failed\n");
            exit(1);
        } else if(rc == 0) {
            char num[10];
            printf("child\n");
            for(int j=0; j<10000; j++) {
                sprintf(num, "%d\n", getpid());
                ssize_t bytes_written = write(fd, num, strlen(num));
                sleep(0.01);
            }
            close(fd);
            exit(0);
        } 
    }

    for (int i = 0; i < 3; i++) {
        wait(NULL);
    }
    close(fd);

    /*
    int rc = fork();
    if(rc<0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if(rc == 0) {
        char num[5];
        printf("child\n");
        for(int j=0; j<1000; j++) {
            for(int i=5; i<10; i++) {
                sprintf(num, "%d\n", i);
                ssize_t bytes_written = write(fd, num, 1);
                sleep(0.01);
            }
        }
    } else {
        char num[5];
        printf("parent\n");
        for(int j=0; j<1000; j++) {
            for(int i=0; i<5; i++) {
                sprintf(num, "%d\n", i);
                ssize_t bytes_written = write(fd, num, 1);
                sleep(0.01);
            }
        }
    }
    */
    return 0;
}