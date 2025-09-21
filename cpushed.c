#include<stdio.h>
#include<stdlib.h>

typedef struct process {
    int pid,at,bt,wt,tt,rt,flag,priority;
} Process;

void takeInput(Process p[],int n) {
    for ( int i=0;i<n;i++) {
        printf("Enter process id, arrival time, burst time, priority for process %d: ", i+1);
        scanf("%d %d %d %d", &p[i].pid, &p[i].at, &p[i].bt, &p[i].priority);
        p[i].pid=i+1;
        p[i].rt=p[i].bt;
        p[i].flag=0;
    }
}

void swap(Process p[], int i, int j) {
    Process temp =p[i];
    p[i]=p[i];
    p[j]=temp;
}

void sortPid(Process p[], int n) {
    for (int i=0;i<n-1;i++) {
        for (int j=0;j<n-i-1;j++) {
            if (p[j].pid>p[j+1].pid) {
                swap(p,j,j+1);
            }
        }
    }
}

void sortArrivalTime(Process p[], int n) {
    for (int i=0;i<n-1;i++) {
        for (int j=0;j<n-i-1;j++) {
            if (p[j].at>p[j+1].at) {
                swap(p,j,j+1);
            }
        }
    }
}

void sortBurstTime(Process p[], int n) {
    for (int i=0;i<n-1;i++) {
        for (int j=0;j<n-i-1;j++) {
            if (p[j].bt>p[j+1].bt) {
                swap(p,j,j+1);
            }
        }
    }
}

void display (Process p[], int n) {
    float avgwt=0, avgtat=0;
    printf("Process ID\tArrival Time\tBurst Time\tPriority\tWaiting Time\tTurnaround Time\n");
    for ( int i=0;i<n;i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", p[i].pid, p[i].at, p[i].bt, p[i].priority, p[i].wt, p[i].tt);
        avgwt+=p[i].wt;
        avgtat+=p[i].tt;
    }
    avgwt/=n;
    avgtat/=n;
    printf("Average Waiting Time: %.2f\n", avgwt);
    printf("Average Turnaround Time: %.2f\n", avgtat);
}

void fcfs(Process p[], int n) {
    int t = 0;
    sortArrivalTime(p,n);
    printf("Gantt Chart:\n");
    for ( int i=0;i<n;i++ ) {
        if(p[i].at>t) {
            printf("%d|**|",t);
            t=p[i].at;
        }
        printf("%d|P%d|",t,p[i].pid);
        t+=p[i].bt;
        p[i].tt=t-p[i].at;
        p[i].wt=p[i].tt-p[i].bt;
    }
    printf("%d\n",t);
    sortPid(p,n);
    display(p,n);
}

void preemptivePriority(Process p[],int n) {
    int t=0,completed=0;
    printf("\nGantt Chart\n");
    while(completed<n) {
        int high_prio=1e9, min_index=-1;
        for(int i=0;i<n;i++) {
            if(p[i].rt>0 && p[i].at<=t && p[i].priority<high_prio) {
                high_prio=p[i].priority;
                min_index=i;
            }
        }
        if(min_index==-1) {
            printf("%d|**|",t);
            t++;
            continue;
        }
        printf("%d|P%d|",t,p[min_index].pid);
        p[min_index].rt--;
        t++;
        if(p[min_index].rt==0) {
            p[min_index].tt=t-p[min_index].at;
            p[min_index].wt=p[min_index].tt-p[min_index].bt;
            completed++;
        }
    }
    printf("%d\n",t);
    sortPid(p,n);
    display(p,n);
}

void srtf(Process p[],int n) {
    sortArrivalTime(p,n);
    int t=0,completed=0;
    printf("Gnatt Chart\n");
    while(completed<n) {
        int min_bt=1e9,min_index=-1;
        for(int i=0;i<n;i++) {
            if(p[i].rt>0 && p[i].at<=t && p[i].bt<min_bt) {
                min_bt=p[i].rt;
                min_index=i;
            }
        }
        if(min_index==-1) {
            printf("%d|**|",t);
            t++;
            continue;
        }
        printf("%d|P%d|",t,p[min_index].pid);
        p[min_index].rt--;
        t++;
        if(p[min_index].rt==0) {
            p[min_index].tt=t-p[min_index].at;
            p[min_index].wt=p[min_index].tt-p[min_index].bt;
            completed++;
        }
    }
    printf("%d\n",t);
    sortPid(p,n);
    display(p,n);
}

void sjf(Process p[],int n) {
    sortArrivalTime(p,n);
    int t=0,completed=0;
    int total=n,maxTime=0;
    for(int i=0;i<n;i++) {
        maxTime+=p[i].bt;
    }
    printf("Gantt Chart\n");
    while(completed<total && t<maxTime) {
        int ready_pro=0,min_bt=1e9,min_index=-1;
        for(int i=0;i<n;i++) {
            if(p[i].rt>0 && p[i].at<=t) {
                ready_pro++;
                if(p[i].bt<min_bt) {
                    min_bt=p[i].bt;
                    min_index=i;
                }
            }
        }
        if(min_index==-1) {
            printf("%d|**|",t);
            t++;
            continue;
        }
        printf("%d|P%d|",t,p[min_index].pid);
        t+=p[min_index].bt;
        p[min_index].tt=t-p[min_index].at;
        p[min_index].wt=p[min_index].tt-p[min_index].bt;
        p[min_index].rt=0;
        completed++;
    }
    printf("%d\n",t);
    sortPid(p,n);
    display(p,n);
}

void nonPremptivePriority(Process p[],int n) {
    sortArrivalTime(p,n);
    int t=0,completed=0;
    int total=n,maxTime=0;
    for(int i=0;i<n;i++) {
        maxTime+=p[i].bt;
    }
    printf("Gantt Chart\n");
    while(completed<total && t<maxTime) {
        int ready_pro=0,high_prio=1e9,high_index=-1;
        for(int i=0;i<n;i++) {
            if(p[i].rt>0 && p[i].at<=t) {
                ready_pro++;
                if(p[i].priority<high_prio) {
                    high_prio=p[i].priority;
                    high_index=i;
                }
            }
        }
        if(high_prio==-1) {
            printf("%d|**|",t);
            t++;
            continue;
        }
        printf("%d|P%d|",t,p[high_prio].pid);
        t+=p[high_index].bt;
        p[high_index].tt=t-p[high_index].at;
        p[high_index].wt=p[high_index].tt-p[high_index].bt;
        p[high_index].rt=0;
        completed++;
    }
    printf("%d\n",t);
    sortPid(p,n);
    display(p,n);
}

void roundRobin(Process p[],int n,int quantum) {
    sortArrivalTime(p,n);
    int t=0,completed=0;
    int *rem_t=malloc(n* sizeof(int));
    printf("Gantt Chart\n");
    for(int i=0;i<n;i++) {
        rem_t[i]=p[i].bt;
    }
    while(completed<n) {
        int all_complete=1;
        for(int i=0;i<n;i++) {
            if(rem_t[i]>0) {
                all_complete=0;
                int execute_time=(rem_t<quantum)? rem_t:quantum;
                printf("%d|P%d|",&t,p[i].pid);
                t+=execute_time;
                rem_t-=execute_time;
                if(rem_t[i]==0) {
                    p[i].tt=t-p[i].at;
                    p[i].wt=p[i].tt-p[i].bt;
                    completed++;
                }
            }
        }
        if(all_complete)
        break;
    }
    printf("%d\n",t);
    free(rem_t);
    sortPid(p,n);
    display(p,n);    
}

int main() {
    int n,quantum;
    printf("Enter the no: of process : ");
    scanf("%d",&n);
    Process p[n];
    takeInput(p,n);
    printf("Enter time quantum for Round Robin : ");
    scanf("%d",&quantum);
    printf("FCFS Scheduling\n");
    fcfs(p,n);
    for(int i=0;i<n;i++) {
        p[i].rt=p[i].bt;
    }
    printf("SJF Scheduling\n");
    sjf(p,n);
    for(int i=0;i<n;i++) {
        p[i].rt=p[i].bt;
    }
    printf("SRTF Scheduling\n");
    srtf(p,n);
    for(int i=0;i<n;i++) {
        p[i].rt=p[i].bt;
    }
    printf("Pre Prio Scheduling\n");
    preemptivePriority(p,n);
    for(int i=0;i<n;i++) {
        p[i].rt=p[i].bt;
    }
    printf("Non Pre Prio Scheduling\n");
    nonPremptivePriority(p,n);
    for(int i=0;i<n;i++) {
        p[i].rt=p[i].bt;
    }
    printf("Round Robin Scheduling\n");
    roundRobin(p,n,quantum);
    return 0;
}