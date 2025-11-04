#include <stdio.h>

void main() {
    int bsize[10], psize[10], bno, pno, flags[10], allocation[10];
    int i, j;

    for (i = 0; i < 10; i++) {
        flags[i] = 0;
        allocation[i] = -1;
    }

    printf("Enter number of blocks: ");
    scanf("%d", &bno);
    printf("Enter size of each block:\n");
    for (i = 0; i < bno; i++)
        scanf("%d", &bsize[i]);

    printf("Enter number of processes: ");
    scanf("%d", &pno);
    printf("Enter size of each process:\n");
    for (i = 0; i < pno; i++)
        scanf("%d", &psize[i]);

    for (i = 0; i < pno; i++) {
        for (j = 0; j < bno; j++) {
            if (flags[j] == 0 && bsize[j] >= psize[i]) {
                allocation[i] = j;
                flags[j] = 1;
                break;
            }
        }
    }

    printf("\nBlock_no\tBlock_size\tProcess_no\tProcess_size\tFragment\n");
    for (i = 0; i < pno; i++) {
        if (allocation[i] != -1)
            printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", allocation[i] + 1, bsize[allocation[i]], i + 1, psize[i], bsize[allocation[i]] - psize[i]);
        else
            printf("Not Allocated for Process %d\n", i + 1);
    }
}

