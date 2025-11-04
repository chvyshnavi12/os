#include <stdio.h>

int main() {
    int stream_len;

    // Input the number of page requests
    printf("Enter the number of inputs: ");
    scanf("%d", &stream_len);

    // Input the page reference stream
    printf("Enter the stream of data: ");
    int incomingStream[stream_len];
    for (int i = 0; i < stream_len; i++) {
        scanf("%d", &incomingStream[i]);
    }

    // Input number of frames
    int frames;
    printf("Enter the number of frames: ");
    scanf("%d", &frames);

    int pageFaults = 0;
    int m, n, s, pages;
    pages = sizeof(incomingStream) / sizeof(incomingStream[0]);

    printf("\nIncoming\tFrame 1\t\tFrame 2\t\tFrame 3\n");

    int temp[frames];
    for (m = 0; m < frames; m++) {
        temp[m] = -1; // initialize frames as empty
    }

    for (m = 0; m < pages; m++) {
        s = 0;

        // Check if page is already in one of the frames
        for (n = 0; n < frames; n++) {
            if (incomingStream[m] == temp[n]) {
                s++;
                pageFaults--; // no new page fault
            }
        }

        pageFaults++;

        // Page replacement logic
        if ((pageFaults <= frames) && (s == 0)) {
            temp[m] = incomingStream[m]; // fill empty frame
        } else if (s == 0) {
            temp[(pageFaults - 1) % frames] = incomingStream[m]; // replace using FIFO
        }

        // Print current state of frames
        printf("%d\t\t\t", incomingStream[m]);
        for (n = 0; n < frames; n++) {
            if (temp[n] != -1)
                printf("%d\t\t\t", temp[n]);
            else
                printf("-\t\t\t");
        }
        printf("\n");
    }

    printf("\nTotal Page Faults: %d\n", pageFaults);
    return 0;
}
