#include <sys/types.h>
#include <stdio.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int x = open("tr.txt", O_WRONLY | O_CREAT);
    if (x == -1) {
        printf("\n FILE NOT FOUND");
    } else {
        printf("\n File opened successfully\n");
        int s = write(x, "vr", strlen("vr"));
        printf("s=%d\n", s);
    }
}
