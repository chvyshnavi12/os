#include <stdio.h>

int main() {
    int memsize = 15;
    int pagesize, nofpage;
    int p[100];       // page table
    int frameno, offset;
    int i;
    int logadd, phyadd;
    int choice = 0;

    printf("Your memory size is %d\n", memsize);
    printf("Enter page size: ");
    scanf("%d", &pagesize);

    nofpage = memsize / pagesize;
    printf("Number of pages = %d\n", nofpage);

    for(i = 0; i < nofpage; i++) {
        printf("Enter the frame number for page %d: ", i);
        scanf("%d", &p[i]);
    }

    do {
        printf("Enter a logical address: ");
        scanf("%d", &logadd);

        frameno = logadd / pagesize;
        offset = logadd % pagesize;
        phyadd = (p[frameno] * pagesize) + offset;

        printf("Physical address is: %d\n", phyadd);

        printf("Do you want to continue? (1/0): ");
        scanf("%d", &choice);

    } while(choice == 1);

    return 0;
}
