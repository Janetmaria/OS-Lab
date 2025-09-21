#include <stdio.h>

int detectDeadlock(int m, int n, int alloc[20][20], int request[20][20], int available[100]) {
     int work[100], seq[100], finish[100]={0}, count=0, index=0;
    for(int j=0;j<m;j++) {
        work[j]=available[j];
    }
    while(count<n) {
        int found=0;
        for(int i=0;i<n;i++) {
            if(finish[i]) continue;
            int canAllocate=1;
            for(int j=0;j<m;j++) {
                if(request[i][j]>work[j]) {
                    canAllocate=0;
                    break;
                }
            }
            if(canAllocate) {
                for(int j=0;j<m;j++) {
                    work[j]+=alloc[i][j];
                }
                found=1;
                seq[index++]=i;
                finish[i]=1;
                count++;
            }
        }
        if(!found) {
            printf("The system is in deadlock state\t");
            for(int i=0;i<n;i++) {
                if(!finish[i]) printf("P%d ",i);
            }
            printf("\n");
            return 0;
        }
    }
    printf("the system is not in deadlock\t Safe Sequence : ");
    for(int i=0;i<n;i++) {
        printf("%d ",seq[i]);
    }
    printf("\n");
    return 1;
    }

int main(){
    int m,n,ch,process,request[20][20],available[100],work[100],alloc[20][20],tot_res[100], seq[100],finish[100]={0},count=0,index=0;
    printf("Enter the number of processes and resource types:\n");
    scanf("%d %d", &n, &m);
    printf("Enter allocation and max requirement of each process:\n");
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            scanf("%d", &alloc[i][j]);
        }
        for(int j = 0; j < m; j++){
            scanf("%d", &request[i][j]);
        }
    }

    printf("Enter the number of instances of each resource type:\n");
    for(int i = 0; i < m; i++){
        scanf("%d", &tot_res[i]);
    }

    for(int i = 0; i < m; i++){
        available[i] = tot_res[i];
    }
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            available[j] -= alloc[i][j];       
        }
    }

    while(1){
        printf("\nMenu:\n1. Make a Request\n2. Check for Deadlock\n3. Exit\n Enter your choice: ");
        scanf("%d", &ch);

        switch(ch){
            case 1:
                printf("Enter requesting process: ");
                scanf("%d", &process);
                printf("Enter the request vector:\n");
                for(int i = 0; i < m; i++){
                    scanf("%d", &request[process][i]);
                }
                detectDeadlock(m, n, alloc, request, available);
                break;
            case 2:    
                detectDeadlock(m, n, alloc, request, available);
                break;
            case 3:
                printf("Exiting...\n");
                return 0;
        }
    }   
}

