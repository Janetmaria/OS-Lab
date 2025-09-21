#include<stdio.h>
int pages[100],frames[100],time[100],n,f;

void input() {
    printf("No: of pages & no; of frames : ");
    scanf("%d%d",&n,&f);
    for(int i=0;i<n;i++) {
        printf("Page Sequence : ");
        scanf("%d",&pages[i]);
    }    
}

int isInFrames(int page) {
    for(int i=0;i<f;i++) {
        if(frames[i]==page)
        return i;
    }
    return -1;
}

void printFrames(int step) {
    printf("Step %d : ",&step+1);
    for(int i=0;i<f;i++) {
        frames[i]==-1 ? printf("_") : printf("%d",&frames[i]);
    }
    printf("\n");
}

void fifo() {
    int index=0,fault=0;
    for(int i=0;i<f;i++) {
        frames[i]=-1;
    }
    for(int i=0;i<n;i++) {
        if(isInFrames(pages[i])==-1) {
            frames[index]=pages[i];
            index=(index+1)%f;
            fault++;
        }
        printFrames(i);
    }
    printf("Page Fault : ",&fault);
}

void lru() {
    int faults=0;
    for(int i=0;i<f;i++) {
        frames[i]=-1;
        time[i]=-1;
    }
    for(int i=0;i<n;i++) {
        if(isInFrames(pages[i])==-1) {
            int leastUsed=0;
            for(int j=1;j<f;j++) {
                if(time[j]<time[leastUsed]) {
                    leastUsed=j;
                }
            }
            frames[leastUsed]=pages[i];
            faults++;
        }
        time[isInFrames(pages[i])]=i;
        printFrames(i);
    }
    printf("Page Fault : ",&faults);
}

void optimal() {
    
}

int main() {
    int choice;
    input();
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