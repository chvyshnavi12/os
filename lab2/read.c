#include <sys/types.h>
#include <stdio.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int x;
    char buf[100] = "";
    x = open("tr.txt", O_RDONLY);
    x = read(x, buf, 100);
    printf("x=%d\n", x);
    buf[x] = '\0';
    printf("Data in the file is : %s", buf);
}
