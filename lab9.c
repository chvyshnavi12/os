#include <stdio.h>

int main() {
    int Max[10][10], need[10][10], alloc[10][10];
    int avail[10], completed[10], safeSequence[10];
    int p, r, i, j, process, count = 0;

    // Input number of processes
    printf("Enter the number of processes: ");
    scanf("%d", &p);

    // Initialize completion array
    for (i = 0; i < p; i++)
        completed[i] = 0;

    // Input number of resources
    printf("\nEnter the number of resources: ");
    scanf("%d", &r);

    // Input Max matrix
    printf("\nEnter the Max Matrix for each process:\n");
    for (i = 0; i < p; i++) {
        printf("For process %d: ", i + 1);
        for (j = 0; j < r; j++)
            scanf("%d", &Max[i][j]);
    }

    // Input Allocation matrix
    printf("\nEnter the Allocation Matrix for each process:\n");
    for (i = 0; i < p; i++) {
        printf("For process %d: ", i + 1);
        for (j = 0; j < r; j++)
            scanf("%d", &alloc[i][j]);
    }

    // Input Available resources
    printf("\nEnter the Available Resources: ");
    for (i = 0; i < r; i++)
        scanf("%d", &avail[i]);

    // Calculate Need matrix
    for (i = 0; i < p; i++)
        for (j = 0; j < r; j++)
            need[i][j] = Max[i][j] - alloc[i][j];

    // Banker's Algorithm Execution
    do {
        printf("\nMax matrix:\t\tAllocation matrix:\n");
        for (i = 0; i < p; i++) {
            for (j = 0; j < r; j++)
                printf("%d ", Max[i][j]);
            printf("\t\t");
            for (j = 0; j < r; j++)
                printf("%d ", alloc[i][j]);
            printf("\n");
        }

        process = -1;

        // Find a process that can safely run
        for (i = 0; i < p; i++) {
            if (completed[i] == 0) { // if not completed
                process = i;
                for (j = 0; j < r; j++) {
                    if (avail[j] < need[i][j]) {
                        process = -1;
                        break;
                    }
                }
                if (process != -1)
                    break;
            }
        }

        // If a process can run, simulate completion
        if (process != -1) {
            printf("\nProcess %d runs to completion!", process + 1);
            safeSequence[count] = process + 1;
            count++;

            for (j = 0; j < r; j++) {
                avail[j] += alloc[process][j];
                alloc[process][j] = 0;
                Max[process][j] = 0;
                completed[process] = 1;
            }
        }

    } while (count != p && process != -1);

    // Print final result
    if (count == p) {
        printf("\n\nThe system is in a SAFE STATE!!\n");
        printf("Safe Sequence: < ");
        for (i = 0; i < p; i++)
            printf("%d ", safeSequence[i]);
        printf(">\n");
    } else {
        printf("\n\nThe system is in an UNSAFE STATE!!\n");
    }

    return 0;
}
