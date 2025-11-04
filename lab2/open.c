#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

int main() {
    int x = open("hello.txt", O_WRONLY);
    printf("%d", x);
    if (x == -1) {
        printf("\n Error");
    } else {
        printf("\n File opened successfully");
    }
    return 0;
}
