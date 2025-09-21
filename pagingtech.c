#include <stdio.h> 
#include <stdlib.h>

void displayPageTable(int pageTable[], int pages) {
    printf("Page Table: \n");
    printf("Page No.\tFrame No.\n");
    for (int i = 0; i < pages; i++) {
        printf("%d\t%d\n", i, pageTable[i]);
    }
}

int main() {
    int memorySize, frameSize, numFrames, numProcesses;
    
    printf("Enter the total memory size: ");
    scanf("%d", &memorySize);
    
    printf("Enter the frame size: ");
    scanf("%d", &frameSize);
    
    numFrames = memorySize / frameSize;
    printf("Total number of frames available: %d\n", numFrames);
    
    printf("Enter the number of processes: ");
    scanf("%d", &numProcesses);
    
    int processSizes[numProcesses], pageTables[numProcesses][100], numPages[numProcesses];
    
    for (int i = 0; i < numProcesses; i++) {
        printf("Enter the size of process %d: ", i);
        scanf("%d", &processSizes[i]);
        numPages[i] = (processSizes[i] + frameSize - 1) / frameSize; // Ceiling division
        
        printf("Enter the page table (frame numbers) for process %d:\n", i);
        for (int j = 0; j < numPages[i]; j++) {
            printf("Page %d -> ", j);
            scanf("%d", &pageTables[i][j]);
        }
    }
    
    int processId, logicalAddress, pageNumber, offset, physicalAddress;
    char cont;
    
    do {
        printf("Enter Process ID: ");
        scanf("%d", &processId);
        
        if (processId < 0 || processId >= numProcesses) {
            printf("Invalid Process ID!\n");
            continue;
        }
        
        displayPageTable(pageTables[processId], numPages[processId]);
        
        printf("Enter Logical Address: ");
        scanf("%d", &logicalAddress);
        
        if (logicalAddress < 0) {
            printf("Error: Logical Address cannot be negative!\n");
        } else if (logicalAddress >= processSizes[processId]) {
            printf("Error: Logical Address %d exceeds Process %d size (%d)!\n", logicalAddress, processId, processSizes[processId]);
        } else {
            pageNumber = logicalAddress / frameSize;
            offset = logicalAddress % frameSize;
            
            if (pageNumber < 0) {
                printf("Page fault occurred! Invalid page number.\n");
            } else {
                physicalAddress = pageTables[processId][pageNumber] * frameSize + offset;
                if (physicalAddress < 0) {
                printf("Page fault occurred! negative...\n");}
                else{
                printf("Physical Address: %d\n", physicalAddress);
                }
            }
        
            printf("Do you want to continue? (y/n): ");
            scanf(" %c", &cont);
        }
    }
    while (cont == 'y' || cont == 'Y');
    return 0;
}