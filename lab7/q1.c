#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>   // <-- important for read(), write(), lseek(), close()

int main() {
    int sf, df;
    sf = open("LAB11.txt", O_RDONLY);
     df = creat("2.txt", 0644); // correct usage
    if (sf == -1) {
        printf("\nLAB11.txt file doesn't exist..\n");
        return 1;
    } else if (df == -1) {
        printf("\nThere is a problem while creating the file..\n");
        return 1;
    } else {
        char buffer[500];
        lseek(sf, 0, SEEK_SET);
        int n = read(sf, buffer, sizeof(buffer));
        if (n > 0) {
            write(df, buffer, n);
            printf("\nSuccessfully copied from LAB11.txt to 2.txt\n");
            printf("\nData written in 2.txt:\n%.*s\n", n, buffer);
        }
        close(sf);
        close(df);
    }

    return 0;
}
