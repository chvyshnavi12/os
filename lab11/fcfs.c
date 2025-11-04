#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, head_movements = 0;

    // Input number of requests
    printf("Enter the number of items in service: ");
    scanf("%d", &n);

    int array[n];

    // Input the requests
    printf("Enter the data: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &array[i]);
    }

    // Input the starting position of the disk head
    int start, next;
    printf("Enter where the head starts: ");
    scanf("%d", &next);

    // Calculate total head movements
    for (int i = 0; i < n; i++) {
        head_movements += abs(next - array[i]);
        next = array[i];
    }

    // Output the result
    printf("Total number of head movements: %d\n", head_movements);

    return 0;
}
