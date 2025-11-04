#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>

int main() {
    fork();
    printf("Using fork() system call\n");
    printf("Process ID = %d\n", getpid());
    return 0;
}
