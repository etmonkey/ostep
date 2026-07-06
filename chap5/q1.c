#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

int main() {
    int x=10;
    int rc = fork();
    if(rc<0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if(rc == 0) {
        printf("child original x: %d\n", x);
        for(int i=0; i<10; i++) {
            sleep(2);
            x = i * 10;
            printf("child x=%d\n", x);
        }
    } else {
        printf("parent original x: %d\n", x);
        while (1) {
            printf("parent x=%d\n", x);
            sleep(1);
        }
    }
    return 0;
}