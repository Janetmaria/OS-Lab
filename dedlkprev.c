#include<stdio.h>

int preventDeadlock(int m,int available[100],int request[100]) {
    for(int j=0;j<m;j++) {
        if(request[j]>available[j]) {
            return 0;
        }
    }
    for(int j=0;j<m;j++) {
        available[j]-=request[j];
    }
    return 1;
}

int main() {
    int m,n,ch,process,request[100],available[100],allo[20][20],max[20][20],tot_res[100];
    printf("Enter the no: of process and resources : ");
    scanf("%d%d",&n,&m);
    printf("Allocation and max matrix\n");
    for(int i=0;i<n;i++) {
        for(int j=0;j<m;j++) {
            scanf("%d",&allo[i][j]);
        }
        for(int j=0;j<m;j++) {
            scanf("%d",&max[i][j]);
        }
    }
    printf("Enter resouce instances : ");
    for(int j=0;j<m;j++) {
        scanf("%d",&tot_res[j]);
        available[j]=tot_res[j];
    }
    while(1) {
        printf("1.Make a rquest 2.Exit\n");
        printf("Enter your choice : ");
        scanf("%d",&ch);
        switch(ch) {
            case 1: printf("Enter requesting process : ");
                    scanf("%d",&process);
                    printf("Enter request matrix : ");
                    for(int j=0;j<m;j++) {
                        scanf("%d",&request[j]);
                    }
                    if(preventDeadlock(m,available,request)) {
                        printf("Request granted\n");
                    } else {
                        printf("Request denied\n");
                    }
                    break;
            case 2: return 0;
        }
    }
}