#include<stdio.h>

int main() {
    int bt[20], p[20], wt[20], tat[20], pr[20];
    int i, j, n, total = 0, pos, temp;
    float avg_wt, avg_tat;

    printf("\n******* Priority Scheduling (Non-Preemptive) ***********\n\n");
    printf("Enter total number of processes: ");
    scanf("%d", &n);

    printf("\nEnter Burst Time and Priority for each process:\n");
    printf("BT  PR\n");
    for(i = 0; i < n; i++) {
        scanf("%d%d", &bt[i], &pr[i]);
        p[i] = i + 1;  // process ID
    }

    // Sort by priority (ascending)
    for(i = 0; i < n; i++) {
        pos = i;
        for(j = i + 1; j < n; j++) {
            if(pr[j] < pr[pos]) // lower priority value = higher priority
                pos = j;
        }

        // Swap priority
        temp = pr[i];
        pr[i] = pr[pos];
        pr[pos] = temp;

        // Swap burst time
        temp = bt[i];
        bt[i] = bt[pos];
        bt[pos] = temp;

        // Swap process ID
        temp = p[i];
        p[i] = p[pos];
        p[pos] = temp;
    }

    wt[0] = 0; // first process has 0 waiting time

    // Calculate waiting time
    for(i = 1; i < n; i++) {
        wt[i] = 0;
        for(j = 0; j < i; j++)
            wt[i] += bt[j];
        total += wt[i];
    }

    avg_wt = (float)total / n;
    total = 0;

    printf("\nProcess\tBurst Time\tPriority\tWaiting Time\tTurnaround Time");
    for(i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i]; // TAT = BT + WT
        total += tat[i];
        printf("\nP[%d]\t\t%d\t\t%d\t\t%d\t\t%d", p[i], bt[i], pr[i], wt[i], tat[i]);
    }

    avg_tat = (float)total / n;

    printf("\n\nAverage Waiting Time = %.2f", avg_wt);
    printf("\nAverage Turnaround Time = %.2f\n", avg_tat);

    return 0;
}
