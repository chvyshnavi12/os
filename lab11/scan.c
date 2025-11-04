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
    int queue[25], n, headPosition, i, j, k;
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
            queue1[temp1++] = temp;  // Requests greater than head
        } else {
            queue2[temp2++] = temp;  // Requests smaller than head
        }
    }

    // Sort queue1 in ascending order (higher than head)
    for (i = 0; i < temp1 - 1; i++) {
        for (j = i + 1; j < temp1; j++) {
            if (queue1[i] > queue1[j]) {
                temp = queue1[i];
                queue1[i] = queue1[j];
                queue1[j] = temp;
            }
        }
    }

    // Sort queue2 in descending order (lower than head)
    for (i = 0; i < temp2 - 1; i++) {
        for (j = i + 1; j < temp2; j++) {
            if (queue2[i] < queue2[j]) {
                temp = queue2[i];
                queue2[i] = queue2[j];
                queue2[j] = temp;
            }
        }
    }

    // Merge queues for SCAN algorithm
    // Left side
    for (i = 1, j = 0; j < temp2; j++, i++) {
        queue[i] = queue2[j];
    }
    queue[i++] = 0;  // End of left side (start of disk)

    // Right side
    for (j = 0; j < temp1; j++, i++) {
        queue[i] = queue1[j];
    }
    queue[i] = maxRange; // End of right side (end of disk)

    queue[0] = headPosition;  // Starting head position

    // Calculate total head movements
    difference = 0;
    printf("\nSequence of head movement: ");
    for (i = 1; i < n + 2; i++) {
        printf("%d ", queue[i]);
        difference += absoluteValue(queue[i - 1] - queue[i]);
    }

    printf("\nTotal head movements: %d\n", difference);

    return 0;
}
