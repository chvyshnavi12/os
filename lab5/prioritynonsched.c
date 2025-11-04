#include <stdio.h>

int main() {
    int n;
    int AT[10], BT[10], PT[10], WT[10], TAT[10], temp[10];
    int t = 0, count = 0, short_p;
    float total_WT = 0, total_TAT = 0, Avg_WT, Avg_TAT;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    printf("Enter Arrival Time, Burst Time, and Priority (lower = higher priority)\n");
    printf("AT  BT  PT\n");
    for (int i = 0; i < n; i++) {
        scanf("%d%d%d", &AT[i], &BT[i], &PT[i]);
        temp[i] = BT[i];  // store original burst times
    }

    PT[9] = 10000; // dummy high priority
    for (t = 0; count != n; t++) {
        short_p = 9;
        for (int i = 0; i < n; i++) {
            if (PT[i] < PT[short_p] && AT[i] <= t && BT[i] > 0) {
                short_p = i;
            }
        }

        BT[short_p]--;

        if (BT[short_p] == 0) {
            count++;
            WT[short_p] = (t + 1) - AT[short_p] - temp[short_p];
            TAT[short_p] = (t + 1) - AT[short_p];
            total_WT += WT[short_p];
            total_TAT += TAT[short_p];
        }
    }

    Avg_WT = total_WT / n;
    Avg_TAT = total_TAT / n;

    printf("\nID\tAT\tBT\tPT\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, AT[i], temp[i], PT[i], WT[i], TAT[i]);
    }

    printf("\nAverage Waiting Time = %.2f", Avg_WT);
    printf("\nAverage Turnaround Time = %.2f\n", Avg_TAT);

    return 0;
}
