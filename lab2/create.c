#include <stdio.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
    if (creat("tr.txt", S_IREAD | S_IWRITE)) {
        printf("File created successfully");
    }
}
