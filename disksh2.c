#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    int request;
    int arrival_time;
    int serviced;
} Request;

void FCFS(Request reqs[], int n, int head) {
    int seek_time = 0, current_head = head, current_time = 0;

    printf("\nFCFS Disk Scheduling Order (with Arrival Time): ");
    for (int i = 0; i < n; i++) {
        // Wait until the request has arrived
        if (reqs[i].arrival_time > current_time)
            current_time = reqs[i].arrival_time;

        printf("%d(at %d) -> ", reqs[i].request, reqs[i].arrival_time);
        seek_time += abs(reqs[i].request - current_head);
        current_head = reqs[i].request;
        current_time++; // move forward in time
    }

    printf("\nTotal Seek Time: %d\n", seek_time);
}

void SSTF(Request reqs[], int n, int head) {
    int seek_time = 0, current_head = head, completed = 0, current_time = 0;

    printf("\nSSTF Disk Scheduling Order (with Arrival Time): ");

    while (completed < n) {
        int min_dist = 1e9, index = -1;

        for (int i = 0; i < n; i++) {
            if (!reqs[i].serviced && reqs[i].arrival_time <= current_time) {
                if (abs(reqs[i].request - current_head) < min_dist) {
                    min_dist = abs(reqs[i].request - current_head);
                    index = i;
                }
            }
        }

        if (index == -1) {
            current_time++; // No request available yet
            continue;
        }

        reqs[index].serviced = 1;
        printf("%d(at %d) -> ", reqs[index].request, reqs[index].arrival_time);
        seek_time += abs(reqs[index].request - current_head);
        current_head = reqs[index].request;
        current_time++;
        completed++;
    }

    printf("\nTotal Seek Time: %d\n", seek_time);
}

int main() {
    int choice, n, head, disk_size;
    Request requests[MAX];
    char direction;

    printf("Enter the number of disk requests: ");
    scanf("%d", &n);
    
    printf("Enter the request queue (format: position arrival_time):\n");
    for (int i = 0; i < n; i++) {
        printf("Request %d: ", i + 1);
        scanf("%d %d", &requests[i].request, &requests[i].arrival_time);
        requests[i].serviced = 0;
    }

    printf("Enter the initial head position: ");
    scanf("%d", &head);
    printf("Enter the disk size: ");
    scanf("%d", &disk_size);

    do {
        // Reset serviced flag for SSTF reruns
        for (int i = 0; i < n; i++) requests[i].serviced = 0;

        printf("\nDisk Scheduling Algorithms \n1. FCFS 2. SSTF 3. Exit \nEnter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                FCFS(requests, n, head);
                break;
            case 2:
                SSTF(requests, n, head);
                break;
            case 3:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice! Please select a valid option.\n");
        }
    } while(choice != 3);

    return 0;
}