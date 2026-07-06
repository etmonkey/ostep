#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>

#define BUFFER_SIZE 1024

int main() {
    int fd = open("./q1.c", O_RDONLY);
    if (fd == -1) {
        perror("open failed");  // 打印系统错误信息
        exit(EXIT_FAILURE);
    }
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    ssize_t total_bytes = 0;

    int rc = fork();
    if(rc<0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if(rc == 0) {
        printf("child\n");
        while ((bytes_read = read(fd, buffer, sizeof(buffer) - 1)) > 0) {
            // 在末尾添加字符串结束符（便于当作字符串处理）
            buffer[bytes_read] = '\0';
            // 处理数据：这里直接打印到屏幕
            printf("%s", buffer);
            total_bytes += bytes_read;
        }
    } else {
        printf("parent\n");
        while ((bytes_read = read(fd, buffer, sizeof(buffer) - 1)) > 0) {
            // 在末尾添加字符串结束符（便于当作字符串处理）
            buffer[bytes_read] = '\0';
            // 处理数据：这里直接打印到屏幕
            printf("%s", buffer);
            total_bytes += bytes_read;
        }
    }
    return 0;
}