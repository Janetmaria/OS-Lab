#include<stdio.h>
int isSafeState(int n,int m,int allo[20][20],int max[20][20],int need[20][20],int available[100]) {
    int work[100],seq[100],finish[100]={0},count=0,index=0;
    for(int j=0;j<m;j++) {
        work[j]=available[j];
    }
    while(count<n) {
        int found=0;
        for(int i=0;i<n;i++) {
            if(finish[i]) continue;
            int canExecute=1;
            for(int j=0;j<m;j++) {
                if(need[i][j]>work[j]) {
                    canExecute=0;
                    break;
                }
            }
            if(canExecute) {
                for(int j=0;j<m;j++) {
                    work[j]+=allo[i][j];
                }
                found=1;
                seq[index++]=i;
                finish[i]=1;
                count++;
            }
        }
        if(!found) {
            printf("System is in unsafe state\n");
            return 0;
        }
    }
    printf("System is in safe state\nSequence : ");
    for(int i=0;i<n;i++) {
        printf("%d",seq[i]);
    }
    printf("\n");
    return 1;
}

int makeRequest(int m,int n,int allo[20][20],int max[20][20],int need[20][20],int available[100],int process,int request[100]) {
    for(int j=0;j<m;j++) {
        if(need[process][j]<request[j]) {
            printf("Request > Need\n");
            return 0;
        }
        else if(available[j]<request[j]) {
            printf("Request > Available\n");
            return 0;
        }
    }
    for(int j=0;j<m;j++) {
        allo[process][j]+=request[j];
        available[j]-=request[j];
        need[process][j]-=request[j];
    }
    if(isSafeState(n,m,allo,max,need,available)) {
        printf("Request Granted\n");
    }
    else {
        for(int j=0;j<m;j++) {
            allo[process][j]-=request[j];
            available[j]+=request[j];
            need[process][j]+=request[j];
        }
        printf("Request Rejected\n");
    }
}

int main() {
    int ch,n,m,allo[20][20],max[20][20],need[20][20],available[100],tot_res[100],process,request[100];
    printf("No: of pro & res : ");
    scanf("%d%d",&n,&m);
    printf("res instance : ");
    for (int j=0;j<m;j++) {
        scanf("%d",&tot_res[j]);
        available[j]=tot_res[j];
    }
    printf("Allo & Max\n");
    for(int i=0;i<n;i++) {
        for(int j=0;j<m;j++) {
            scanf("%d",&allo[i][j]);
        }
        for(int j=0;j<m;j++) {
            scanf("%d",&max[i][j]);
        }
    }
    printf("Need\n");
    for(int i=0;i<n;i++) {
        for(int j=0;j<m;j++) {
            need[i][j]=max[i][j]-allo[i][j];
            printf("%d",need[i][j]);
            available[j]-=allo[i][j];
        }
        printf("\n");
    }
    printf("Available : ");
    for(int j=0;j<m;j++) {
        printf("%d",available[j]);
    }
    printf("\n");

    while(1){
        printf("\1.Check State \2.Make Request \3.Exit\n Enter your choice: ");
        scanf("%d", &ch);
        switch(ch){
            case 1: isSafeState(n,m,allo,max,need,available);
                    break;
            case 2: printf("Enter process making request : ");
                    scanf("%d",&process);
                    printf("Enter request vector : ");
                    for(int j=0;j<m;j++) {
                        scanf("%d",&request[j]);
                    }
                    makeRequest(m,n,allo,max,need,available,process,request);
                    break;
            case 3: printf("Exiting...\n");
                    return 0;
        }
    }   
}