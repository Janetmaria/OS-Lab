#include <stdio.h>

#define MAX 100

int pages[MAX], frames[MAX], time[MAX], n, f;

// Function to take user input
void getInput() {
    printf("Enter number of pages: ");
    scanf("%d", &n);
    printf("Enter page sequence:\n");
    for (int i = 0; i < n; i++) scanf("%d", &pages[i]);
    printf("Enter number of frames: ");
    scanf("%d", &f);
}

// Function to check if a page is in frames (Returns index if found, else -1)
int isInFrames(int page) {
    for (int i = 0; i < f; i++) if (frames[i] == page) return i;
    return -1;
}

// Function to print current frames
void printFrames(int step) {
    printf("Step %d: ", step + 1);
    for (int i = 0; i < f; i++) frames[i] == -1 ? printf("_ ") : printf("%d ", frames[i]);
    printf("\n");
}

// FIFO Page Replacement
void fifo() {
    int front = 0, faults = 0;
    for (int i = 0; i < f; i++) frames[i] = -1;

    for (int i = 0; i < n; i++) {
        if (isInFrames(pages[i]) == -1) {
            frames[front] = pages[i];
            front = (front + 1) % f;
            faults++;
        }
        printFrames(i);
    }
    printf("Total Page Faults (FIFO): %d\n", faults);
}

// LRU Page Replacement
void lru() {
    int faults = 0;
    for (int i = 0; i < f; i++) frames[i] = -1, time[i] = -1;

    for (int i = 0; i < n; i++) {
        int idx = isInFrames(pages[i]);
        if (idx == -1) {
            int leastUsed = 0;
            for (int j = 1; j < f; j++) if (time[j] < time[leastUsed]) leastUsed = j;
            frames[leastUsed] = pages[i];
            faults++;
        }
        time[isInFrames(pages[i])] = i;
        printFrames(i);
    }
    printf("Total Page Faults (LRU): %d\n", faults);
}

// Optimal Page Replacement
void optimal() {
    int faults = 0;
    for (int i = 0; i < f; i++) frames[i] = -1;

    for (int i = 0; i < n; i++) {
        if (isInFrames(pages[i]) == -1) {
            int replaceIdx = -1, farthest = -1;
            for (int j = 0; j < f; j++) {
                int nextUse = -1;
                for (int k = i + 1; k < n; k++) if (frames[j] == pages[k]) { nextUse = k; break; }
                if (nextUse == -1) { replaceIdx = j; break; }
                if (nextUse > farthest) farthest = nextUse, replaceIdx = j;
            }
            frames[replaceIdx] = pages[i];
            faults++;
        }
        printFrames(i);
    }
    printf("Total Page Faults (Optimal): %d\n", faults);
}

// Main Function (Menu-driven)
int main() {
    int choice;
    getInput();
    do {
        printf("\n--- Page Replacement Menu ---\n1. FIFO\n2. LRU\n3. Optimal\n4. Exit\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: fifo(); break;
            case 2: lru(); break;
            case 3: optimal(); break;
            case 4: printf("Exiting program...\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 4);
    return 0;
}