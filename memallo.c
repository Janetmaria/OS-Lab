#include<stdio.h>
int nh,np,proSize[30],holeSize[30],remHoleSize[30],usedHole[30],alloPro[30];
 
void input() {
    printf("Enter the no: of process : ");
    scanf("%d",&np);
    printf("Enter the size of each process\n");
    for(int i=0;i<np;i++) {
        scanf("%d",&proSize[i]);
    }
    printf("Enter the no: of holes : ");
    scanf("%d",&nh);
    printf("Enter the size of each hole\n");
    for(int i=0;i<nh;i++) {
        scanf("%d",&holeSize[i]);
    }
}

void copy() {
    for(int i=0;i<nh;i++) {
        remHoleSize[i]=holeSize[i];
    }
    for(int i=0;i<np;i++) {
        alloPro[i]=0;
        usedHole[i]=-1;
    }
}

void firstFit() {
    copy();
    for(int i=0;i<np;i++) {
        for(int j=0;j<nh;j++) {
            if(remHoleSize[j]>=proSize[i]) {
                remHoleSize[j]-=proSize[i];
                alloPro[i]=1;
                usedHole[i]=j+1;
                break;
            }
        }
    }
}

void bestFit() {
    copy();
    for(int i=0;i<np;i++) {
        int bestIndex=-1;
        for(int j=0;j,nh;j++) {
            if(remHoleSize[j]>=proSize[i]) {
                if(bestIndex==-1 || remHoleSize[j]<remHoleSize[bestIndex]) {
                    bestIndex=j;
                }
            }
        }
        if(bestIndex!=-1) {
            remHoleSize[bestIndex]-=proSize[i];
            alloPro[i]=1;
            usedHole[i]=bestIndex+1;
        }
    }
}

void worstFit() {
    copy();
    for(int i=0;i,np;i++) {
        int worstIndex=-1;
        for(int j=0;j,nh;j++) {
            if(remHoleSize[j]>=proSize[i]) {
                if(worstIndex==-1 || remHoleSize[j]>remHoleSize[worstIndex]) {
                    worstIndex=j;
                }
            }
        }
        if(worstIndex!=-1) {
            remHoleSize[worstIndex]-=proSize[i];
            alloPro[i]=1;
            usedHole[i]=worstIndex+1;
        }
    }
}

void print() {
    printf("\nPid\tSize\tHole\n");
    for(int i=0;i<np;i++) {
        printf("%d\t%d",&i+1,proSize[i]);
        if(alloPro[i]!=1) {
            printf("\tNot Allocated\n");
        } else {
            printf("\t%d\n",&usedHole[i]);
        }
    }
}

int main() {
    int choice;
    input();
    do {
        printf("\n1.First Fit 2.Best Fit 3.Worst Fit 4.Exit\nEnter choice : ");
        scanf("%d",&choice);
        switch (choice) {
        case 1:
            firstFit();
            print();
            break;
        case 2:
            bestFit();
            print();
            break;
        case 3:
            worstFit();
            print();
            break;
        case 4:
            printf("\nExiting....\n");
            break;
        default:
            printf("Invalid Choice\n");
            break;
        }
    }while(choice!=4);
    return 0;
}