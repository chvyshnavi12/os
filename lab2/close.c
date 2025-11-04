#include <sys/types.h>
#include <stdio.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int x = open("tr.txt", O_WRONLY);
    printf("%d", x);
    if (x == -1) {
        printf("\n Error");
    } else {
        printf("\nfile opened successfully");

        if (close(x) == 0) {
            printf("\nfile closed");
        } else {
            printf("\n Error occurred");
        }
    }
}
