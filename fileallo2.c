#include <stdio.h>
#include <stdlib.h>

#define MAX_SECTORS 100

int totalSectors, initialFreeCount;
int memory[MAX_SECTORS]; // Memory array (0 = occupied, 1 = free)
int freeSectors[MAX_SECTORS], freeCount;

// Function to initialize memory
void initializeMemory() {
    for (int i = 0; i < totalSectors; i++) {
        memory[i] = 0; // Mark all sectors as occupied initially
    }

    // Mark free sectors from user input
    for (int i = 0; i < freeCount; i++) {
        memory[freeSectors[i]] = 1; // Mark free blocks
    }

    initialFreeCount = freeCount; // Store initial free sector count
}

// Function to restore the initial memory state before executing next operation
void restoreMemory() {
    freeCount = initialFreeCount;
    for (int i = 0; i < totalSectors; i++) {
        memory[i] = 0; // Reset all to occupied
    }

    for (int i = 0; i < freeCount; i++) {
        memory[freeSectors[i]] = 1; // Restore free sectors
    }
}

// Sequential Allocation
void sequentialAllocation(int fileID, int fileSize) {
    int start = -1;
    
    // Find contiguous free space
    for (int i = 0; i <= totalSectors - fileSize; i++) {
        int found = 1;
        for (int j = 0; j < fileSize; j++) {
            if (memory[i + j] == 0) {
                found = 0;
                break;
            }
        }
        if (found) {
            start = i;
            break;
        }
    }

    if (start == -1) {
        printf("File %d: No contiguous space available!\n", fileID);
        return;
    }

    for (int i = start; i < start + fileSize; i++) {
        memory[i] = 0; // Allocate space
    }

    freeCount -= fileSize;
    printf("File %d allocated sequentially from sector %d to %d\n", fileID, start, start + fileSize - 1);
    printf("Updated free sectors: %d\n", freeCount);
}

// Indexed Allocation
void indexedAllocation(int fileID, int fileSize) {
    int indexBlock = -1;
    
    // Find an index block
    for (int i = 0; i < totalSectors; i++) {
        if (memory[i] == 1) {
            indexBlock = i;
            memory[i] = 0; // Allocate index block
            break;
        }
    }

    if (indexBlock == -1) {
        printf("File %d: No free sector for index block!\n", fileID);
        return;
    }

    int allocatedBlocks[fileSize], count = 0;
    for (int i = 0; i < totalSectors && count < fileSize; i++) {
        if (memory[i] == 1) {
            allocatedBlocks[count++] = i;
            memory[i] = 0;
        }
    }

    if (count < fileSize) {
        printf("File %d: Not enough free sectors for allocation!\n", fileID);
        memory[indexBlock] = 1; // Free index block
        return;
    }

    freeCount -= (fileSize + 1);
    printf("File %d allocated using Indexed Allocation. Index block at %d -> Blocks: ", fileID, indexBlock);
    for (int i = 0; i < fileSize; i++) {
        printf("%d ", allocatedBlocks[i]);
    }
    printf("\nUpdated free sectors: %d\n", freeCount);
}

// Linked Allocation
void linkedAllocation(int fileID, int fileSize) {
    int firstBlock = -1, prevBlock = -1;
    int count = 0;

    for (int i = 0; i < totalSectors && count < fileSize; i++) {
        if (memory[i] == 1) {
            memory[i] = 0;
            if (firstBlock == -1) firstBlock = i;
            if (prevBlock != -1) printf("%d -> ", prevBlock);
            printf("%d ", i);
            prevBlock = i;
            count++;
        }
    }

    if (count < fileSize) {
        printf("\nFile %d: Not enough free sectors for allocation!\n", fileID);
        return;
    }

    freeCount -= fileSize;
    printf("\nFile %d allocated using Linked Allocation starting at sector %d\n", fileID, firstBlock);
    printf("Updated free sectors: %d\n", freeCount);
}

// Display Memory Status
void displayMemory() {
    printf("Memory Status: ");
    for (int i = 0; i < totalSectors; i++) {
        printf("%d ", memory[i]);
    }
    printf("\nTotal free sectors: %d\n", freeCount);
}

// Main function
int main() {
    int choice, fileSize, numFiles;

    printf("Enter total number of sectors: ");
    scanf("%d", &totalSectors);
    
    printf("Enter number of free sectors: ");
    scanf("%d", &freeCount);
    initialFreeCount = freeCount;

    printf("Enter the free sector sequence: ");
    for (int i = 0; i < freeCount; i++) {
        scanf("%d", &freeSectors[i]);
    }

    initializeMemory();

    printf("Enter number of files: ");
    scanf("%d", &numFiles);

    while (1) {
        printf("\nFile Allocation Strategies:\n");
        printf("1. Sequential Allocation\n");
        printf("2. Indexed Allocation\n");
        printf("3. Linked Allocation\n");
        printf("4. Display Memory Status\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 5) break;

        for (int i = 1; i <= numFiles; i++) {
            printf("Enter size of File %d: ", i);
            scanf("%d", &fileSize);

            if (fileSize > freeCount) {
                printf("File %d: Not enough free space available!\n", i);
                continue;
            }

            switch (choice) {
                case 1:
                    sequentialAllocation(i, fileSize);
                    break;
                case 2:
                    indexedAllocation(i, fileSize);
                    break;
                case 3:
                    linkedAllocation(i, fileSize);
                    break;
                default:
                    printf("Invalid choice! Try again.\n");
            }
        }

        restoreMemory(); // Restore memory state after each operation
    }

    return 0;
}