#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdio.h>

int main() {
    int nf;
    char buf[10];
    nf = open("tr.txt", O_RDWR);
    write(nf, buf, 10);
    lseek(nf, 5, SEEK_CUR);  // skips 5 characters from current position
    write(nf, buf, 10);
}
