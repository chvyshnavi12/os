#include<stdio.h>
#include<limits.h> // for INT_MAX

struct process {
    int WT, AT, BT, TAT, PT;
};

int main() {
    struct process a[10];
    int n, temp[10], t, count = 0, short_p;
    float total_WT = 0, total_TAT = 0;
    
    printf("Enter the number of processes: ");
    scanf("%d", &n);
    printf("Enter Arrival Time, Burst Time, and Priority:\n");
    printf("AT BT PT\n");
    for (int i = 0; i < n; i++) {
        scanf("%d %d %d", &a[i].AT, &a[i].BT, &a[i].PT);
        temp[i] = a[i].BT; // store original BT
    }

    for (t = 0; count != n; t++) {
        short_p = -1;
        int minPT = INT_MAX;

        // Find process with highest priority (lowest PT value)
        for (int i = 0; i < n; i++) {
            if (a[i].AT <= t && a[i].BT > 0 && a[i].PT < minPT) {
                minPT = a[i].PT;
                short_p = i;
            }
        }

        if (short_p == -1) {
            // No process available yet (CPU idle)
            continue;
        }

        a[short_p].BT--;

        if (a[short_p].BT == 0) {
            count++;
            int finish_time = t + 1;
            a[short_p].WT = finish_time - a[short_p].AT - temp[short_p];
            a[short_p].TAT = finish_time - a[short_p].AT;
            total_WT += a[short_p].WT;
            total_TAT += a[short_p].TAT;
        }
    }

    printf("\nID\tAT\tBT\tPT\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, a[i].AT, temp[i], a[i].PT, a[i].WT, a[i].TAT);
    }

    printf("\nAverage Waiting Time: %.2f", total_WT / n);
    printf("\nAverage Turn Around Time: %.2f\n", total_TAT / n);

    return 0;
}
