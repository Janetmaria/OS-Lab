#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void FCFS(int requests[], int n, int head) {
    int seek_time = 0,current_head = head;
    
    printf("\nFCFS Disk Scheduling Order: ");
    for (int i = 0; i < n; i++) {
        printf("%d -> ", requests[i]);
        seek_time += abs(requests[i] - current_head);
        current_head = requests[i];
    }
    printf("\nTotal Seek Time: %d\n", seek_time);
}

void SCAN(int requests[], int n, int head, int disk_size, char direction) {
    int seek_time = 0, current_head = head;
    int left[MAX], right[MAX], l = 0, r = 0;

    // Separating requests based on head movement direction
    for (int i = 0; i < n; i++) {
        if (requests[i] < head)
            left[l++] = requests[i];
        else
            right[r++] = requests[i];
    }

    // Sorting left and right arrays
    for (int i = 0; i < l - 1; i++)
        for (int j = 0; j < l - i - 1; j++)
            if (left[j] > left[j + 1])
                { int temp = left[j]; left[j] = left[j + 1]; left[j + 1] = temp; }

    for (int i = 0; i < r - 1; i++)
        for (int j = 0; j < r - i - 1; j++)
            if (right[j] > right[j + 1])
                { int temp = right[j]; right[j] = right[j + 1]; right[j + 1] = temp; }

    printf("\nSCAN Disk Scheduling Order: ");
    
    if (direction == 'L') {
        for (int i = l - 1; i >= 0; i--) {
            printf("%d -> ", left[i]);
            seek_time += abs(current_head - left[i]);
            current_head = left[i];
        }
        seek_time += abs(current_head - 0);
        current_head = 0;
        printf("0 -> ");
        
        for (int i = 0; i < r; i++) {
            printf("%d -> ", right[i]);
            seek_time += abs(current_head - right[i]);
            current_head = right[i];
        }
    } else {
        for (int i = 0; i < r; i++) {
            printf("%d -> ", right[i]);
            seek_time += abs(current_head - right[i]);
            current_head = right[i];
        }
        seek_time += abs(current_head - (disk_size - 1));
        current_head = disk_size - 1;
        printf("%d -> ", disk_size - 1);
        
        for (int i = l - 1; i >= 0; i--) {
            printf("%d -> ", left[i]);
            seek_time += abs(current_head - left[i]);
            current_head = left[i];
        }
    }
    printf("\nTotal Seek Time: %d\n", seek_time);
}

void C_SCAN(int requests[], int n, int head, int disk_size) {
    int seek_time = 0, current_head = head;
    int left[MAX], right[MAX], l = 0, r = 0;

    // Separating requests based on head movement
    for (int i = 0; i < n; i++) {
        if (requests[i] < head)
            left[l++] = requests[i];
        else
            right[r++] = requests[i];
    }
// Sorting left and right arrays
    for (int i = 0; i < l - 1; i++)
        for (int j = 0; j < l - i - 1; j++)
            if (left[j] > left[j + 1])
                { int temp = left[j]; left[j] = left[j + 1]; left[j + 1] = temp; }

    for (int i = 0; i < r - 1; i++)
        for (int j = 0; j < r - i - 1; j++)
            if (right[j] > right[j + 1])
                { int temp = right[j]; right[j] = right[j + 1]; right[j + 1] = temp; }

    printf("\nC-SCAN Disk Scheduling Order: ");

    for (int i = 0; i < r; i++) {
        printf("%d -> ", right[i]);
        seek_time += abs(current_head - right[i]);
        current_head = right[i];
    }
    seek_time += abs(current_head - (disk_size - 1));
    current_head = disk_size - 1;
    printf("%d -> ", disk_size - 1);

    seek_time += abs(current_head - 0);
    current_head = 0;
    printf("0 -> ");

    for (int i = 0; i < l; i++) {
        printf("%d -> ", left[i]);
        seek_time += abs(current_head - left[i]);
        current_head = left[i];
    }
    printf("\nTotal Seek Time: %d\n", seek_time);
}

int main() {
    int choice, n, head, disk_size, requests[MAX];
    char direction;
    printf("Enter the number of disk requests: ");
    scanf("%d", &n);
    printf("Enter the request queue: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &requests[i]);
    printf("Enter the initial head position: ");
    scanf("%d", &head);
    printf("Enter the disk size: ");
    scanf("%d", &disk_size);

    do {
        printf("\nDisk Scheduling Algorithms \n1. FCFS 2. SCAN 3. C-SCAN 4. Exit \nEnter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                FCFS(requests, n, head);
                break;
            case 2:
                printf("Enter head movement direction (L for Left, R for Right): ");
                scanf(" %c", &direction);
                SCAN(requests, n, head, disk_size, direction);
                break;
            case 3:
                C_SCAN(requests, n, head, disk_size);
                break;
            case 4:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice! Please select a valid option.\n");
        }
    } while(choice!=4);
    return 0;
}