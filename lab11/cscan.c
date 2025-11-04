#include <stdio.h>
#include <stdlib.h>
// Function to return absolute value
int absoluteValue(int x) {
    if (x > 0)
        return x;
    else
        return x * -1;
}

int main() {
    int queue[25], n, headPosition, i, j;
    int seek = 0, maxRange, difference, temp;
    int queue1[20], queue2[20], temp1 = 0, temp2 = 0;
    float averageSeekTime;

    // Input maximum disk range
    printf("Enter the maximum range of Disk: ");
    scanf("%d", &maxRange);

    // Input number of requests
    printf("Enter the number of queue requests: ");
    scanf("%d", &n);

    // Input initial head position
    printf("Enter the initial head position: ");
    scanf("%d", &headPosition);

    // Input disk positions to be read
    printf("Enter the disk positions to be read (queue): ");
    for (i = 0; i < n; i++) {
        scanf("%d", &temp);
        if (temp > headPosition) {
            queue1[temp1++] = temp;  // Requests higher than head
        } else {
            queue2[temp2++] = temp;  // Requests lower than head
        }
    }

    // Sort queue1 (higher than head) in ascending order
    for (i = 0; i < temp1 - 1; i++) {
        for (j = i + 1; j < temp1; j++) {
            if (queue1[i] > queue1[j]) {
                temp = queue1[i];
                queue1[i] = queue1[j];
                queue1[j] = temp;
            }
        }
    }

    // Sort queue2 (lower than head) in ascending order
    for (i = 0; i < temp2 - 1; i++) {
        for (j = i + 1; j < temp2; j++) {
            if (queue2[i] > queue2[j]) {
                temp = queue2[i];
                queue2[i] = queue2[j];
                queue2[j] = temp;
            }
        }
    }

    // Merge queue1 into main queue starting from head
    for (i = 1, j = 0; j < temp1; i++, j++) {
        queue[i] = queue1[j];
    }
    queue[i] = maxRange;  // End of right side
    queue[i + 1] = 0;     // Move to start for left side

    // Merge queue2 into main queue
    for (i = temp1 + 3, j = 0; j < temp2; i++, j++) {
        queue[i] = queue2[j];
    }

    queue[0] = headPosition;  // Initial head position

    // Calculate total seek time
    seek = 0;
    for (j = 0; j <= n + 1; j++) {
        difference = absoluteValue(queue[j + 1] - queue[j]);
        seek += difference;
        printf("Disk head moves from position %d to %d with Seek %d\n",
               queue[j], queue[j + 1], difference);
    }

    averageSeekTime = seek / (float)n;

    printf("Total Seek Time = %d\n", seek);
    printf("Average Seek Time = %f\n", averageSeekTime);

    return 0;
}
