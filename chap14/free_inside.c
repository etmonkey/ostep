#include<stdio.h>
#include<stdlib.h>

int main() {
    int *data = (int*) malloc(100*sizeof(int));
    free(data+10);
    return 0;
}
