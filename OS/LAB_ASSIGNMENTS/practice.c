#include<stdio.h>
#include<stdlib.h>

struct processes{
    int pid;
    int at;
    int bt;
    int ct;
    int tat;
    int wt;
    int isCompleted;
};

void sjf(struct processes p[], int n){
    int currT = 0 ; int completed = 0 ; 
    while(completed < n){
        int idx = -1;
        int minbt = 9999;

        for(int i = 0 ; i < n ; i++){
            if(p[i].at <= currT && p[i].isCompleted == 0){
                if(p[i].bt < minbt){
                    minbt = p[i].bt;
                    idx = i;
                }
            }
        }

        if(idx != -1){
            p[idx].ct = currT + p[idx].bt;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            p[idx].isCompleted = 1;

            currT = p[idx].ct;
            completed++;
        } else {
            currT++;
        }
    }

    printf("\n ------SJF Scheduling(Non-preemptive)------\n");
    printf("PID\tAT\tBT\tCT\tTAT\tWT\n");
    printf("-------------------------------------------\n");
    for(int i = 0 ; i < n ; i++){
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid , p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }
    printf("-------------------------------------------\n");
}

int main(){
    int n;
    printf("Enter number of processes : ");
    scanf("%d", &n);

    struct processes p[n];

    for(int i = 0 ; i < n ; i++){
        p[i].pid = i + 1;
        printf("Enter the AT and BT of P%d : ", i + 1);
        scanf("%d %d", &p[i].at, &p[i].bt);
        p[i].isCompleted = 0;
    }

    sjf(p, n);

    return 0;
}