#include <stdio.h>

int main() {
    int n, m, i;
    printf("Enter the number of processes: ");
    scanf("%d", &n);
    int process[n];
    printf("Enter the size of processes:\n");
    for (i = 0; i < n; i++)
        scanf("%d", &process[i]);

    printf("Enter the number of memory blocks: ");
    scanf("%d", &m);
    int blocks[m];
    printf("Enter the size of blocks:\n");
    int total = 0;
    for (i = 0; i < m; i++) {
        scanf("%d", &blocks[i]);
        total += blocks[i];
    }

    int job[m], frag[m], check[m];
    for (i = 0; i < m; i++)
        check[i] = 0;

    int used = 0, j1, j, k, max, l;
    i = 0;

    while (i < n) {
        max = -1;
        j1 = -1;
        l = -1;
        for (j = 0; j < m; j++) {
            max = blocks[j];
            if (max >= process[i] && check[j] == 0) {
                if (l == -1 || max > blocks[l])
                    l = j;
            }
        }
        if (l != -1) {
            job[l] = i + 1;
            frag[l] = blocks[l] - process[i];
            used += process[i];
            check[l] = 1;
        }
        i++;
    }

    printf("\nBlock_size\tProcess_size\tProcess_no\tFragmentation\n");
    for (i = 0; i < m; i++) {
        printf("%d\t\t", blocks[i]);
        if (check[i] == 1)
            printf("%d\t\t%d\t\t%d\n", process[job[i] - 1], job[i], frag[i]);
        else
            printf("Not allocated\n");
    }

    printf("\nTotal memory allocation: %d\n", total);
    printf("Memory used: %d\n", used);
    return 0;
}

