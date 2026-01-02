#include <stdio.h>

//step-1 struct
struct process{
    int pid;
    int at;
    int bt;
    int ct;
    int tat;
    int wt;
    int rt;
};

// YOUR UNCHANGED ALGORITHM
void roundRobin(struct process p[], int n, int tq){
    //Step-2, variables
    int time = 0, completed = 0;
    float total_tat = 0 , total_wt = 0;
    int q[200], front = 0 , rear = 0;
    int visited[10] = {0} ;
    int timeline[200], tindex = 0;

    for(int i = 0 ; i < n ; i++) p[i].rt = p[i].bt; //Step-3, initiatlize RT

    //step-4, start from the earliest AT and enqueue it;
    int first = 0;
    for(int i = 1 ; i < n ; i++){
        if(p[first].at > p[i].at){
            first = i;
        }
    }
    q[rear++] = first;
    time = p[first].at;
    visited[first] = 1;

    printf("\n\nRound Robin (TQ=%d) ----------\n", tq);
    printf("Gantt Chart:\n\n----------------------------------------------\n");

    //Step-5, begin the loop
    while(completed != n){
        //step A: handle the empty queue
        if(front == rear){
            int next = -1;
            // Find the *unvisited* process with the earliest arrival time
            for(int i = 0 ; i < n ;i++){
                if(p[i].rt > 0 && !visited[i]) {
                    if (next == -1 || p[i].at < p[next].at) {
                        next = i;
                    }
                }
            }

            if(next != -1){
                if(time < p[next].at) time = p[next].at;
                q[rear++] = next;
                visited[next] = 1;
            } 
            // else {
            //      // No unvisited processes left, but queue is empty.
            //      // This can happen if all remaining processes are already in the queue.
            //      // If all processes are done, this loop should have exited.
            //      // Let's check for any process with rt > 0
            //      int next_process_at_all = -1;
            //      for(int i=0; i<n; i++) {
            //          if(p[i].rt > 0) {
            //              next_process_at_all = i;
            //              break;
            //          }
            //      }
            //      if(next_process_at_all == -1) break; // All are truly completed
            // }
        }

        //step B: dequeue and execute
        int idx = q[front++];
        if(p[idx].rt <= 0) continue;

        //Step C: Gant Chart Start
        timeline[tindex++] = time;
        printf("| P%d ", p[idx].pid);

        //step D: Execute TQ | RT
        int exec = (p[idx].rt > tq) ? tq : p[idx].rt;
        p[idx].rt -= exec;
        time += exec;

        //step E:  enqueue new process in the ready queue whose arrival <= time, not visited , rt > 0, i!=idx
        for(int i = 0 ; i < n ; i++){
            if(i != idx && !visited[i] && p[i].rt > 0 && p[i].at <= time){
                q[rear++] = i;
                visited[i] = 1;
            }
        }

        //step F: Requeue or finish
        if(p[idx].rt > 0){
            q[rear++] = idx;
        } else {
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            total_tat += p[idx].tat;
            total_wt += p[idx].wt;
            completed++;
        }
    } timeline[tindex++] = time;

    //step 6: Printing

    printf("|\n----------------------------------------------\n");

    //print the timeline
    for(int i = 0; i < tindex; i++){
        printf("%-5d", timeline[i]);
    }printf("\n");

    //PRINT THE TABLE *AFTER* CALCULATING
    printf("\n--- Optimal Results ---\n");
    printf("P\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i = 0; i < n; i++){
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", 
               p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }

    printf("\nAverage Waiting Time = %.2f", total_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat / n);
}

// YOUR UNCHANGED ALGORITHM
void fcfs(struct process p[], int n) {
    float total_tat = 0, total_wt = 0;
    int timeline[200], tindex = 0;

    // Step 1: Sort by arrival time
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (p[i].at > p[j].at) {
                struct process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    printf("\nFCFS----------\n");
    printf("GANTT CHART:: \n----------------------------------------------\n");

    int time = 0;
    for (int i = 0; i < n; i++) {
        if (time < p[i].at) { 
            time = p[i].at;  // skip idle time
        }

        printf("| P%d ", p[i].pid);
        timeline[tindex++] = time;

        time += p[i].bt;
        p[i].ct = time;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
        total_tat += p[i].tat;
        total_wt += p[i].wt;
    } timeline[tindex++] = time;


    printf("|\n----------------------------------------------\n");

    // Print timeline
    for (int i = 0; i < tindex; i++) {
        printf("%-5d", timeline[i]);
    }
    printf("\n");

    //PRINT THE TABLE *AFTER* CALCULATING
    printf("\n--- FCFS Results ---\n");
    printf("P\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i = 0; i < n; i++){
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", 
               p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }

    // Print averages
    printf("\nAverage Waiting Time = %.2f", total_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat / n);
}

// YOUR UNCHANGED ALGORITHM
void sjfPreemptive(struct process p[], int n) {
    int completed = 0, time = 0, shortest = -1;
    float total_tat = 0, total_wt = 0;
    int min_rt, finish_time;
    int timeline[200], tindex = 0;
    int is_completed[10] = {0};

    // initialize remaining time
    for (int i = 0; i < n; i++) {
        p[i].rt = p[i].bt;
    }

    printf("\nSJF (Preemptive) ----------\n");
    printf("GANTT CHART:: \n----------------------------------------------\n");

    while (completed != n) {
        shortest = -1;
        min_rt = 99999;

        // Step 1: find process with smallest remaining time among arrived ones
        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && p[i].rt > 0 && p[i].rt < min_rt) {
                min_rt = p[i].rt;
                shortest = i;
            }
        }

        // If no process is available, move time forward
        if (shortest == -1) {
            time++;
            continue;
        }

        // Record Gantt Chart start point
        if (tindex == 0 || timeline[tindex - 1] != time) {
            printf("| P%d ", p[shortest].pid);
            timeline[tindex++] = time;
        }

        // Step 2: execute process for 1 time unit
        p[shortest].rt--;
        time++;

        // Step 3: if completed
        if (p[shortest].rt == 0) {
            p[shortest].ct = time;
            is_completed[shortest] = 1;
            completed++;
        }
    }
    timeline[tindex++] = time;
    printf("|\n----------------------------------------------\n");

    // Calculate TAT and WT
    for (int i = 0; i < n; i++) {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
        total_tat += p[i].tat;
        total_wt += p[i].wt;
    }

    // Print timeline
    for (int i = 0; i < tindex; i++) {
        printf("%-5d", timeline[i]);
    }
    printf("\n");

    //PRINT THE TABLE *AFTER* CALCULATING
    printf("\n--- Optimal Results ---\n");
    printf("P\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i = 0; i < n; i++){
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", 
               p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }

    // Averages
    printf("\nAverage WaitingTime = %.2f", total_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat / n);
}


// ============== NEW MENU-DRIVEN MAIN FUNCTION ==============
int main(){
    int tq, n, choice;
    struct process p[10];
    struct process p_orig[10]; // Backup array to store original data

    printf("--- CPU Scheduling Simulator ---\n");
    printf("Enter the number of Processes: ");
    scanf("%d", &n);

    // --- Get Data ONCE into the backup array ---
    for(int i = 0; i < n; i++){
        p_orig[i].pid = i + 1;
        printf("Enter the AT and BT of P%d: ", i + 1);
        scanf("%d %d", &p_orig[i].at, &p_orig[i].bt);
        
        // Initialize all other values
        p_orig[i].rt = p_orig[i].bt;
        p_orig[i].ct = 0;
        p_orig[i].tat = 0;
        p_orig[i].wt = 0;
    }

    printf("\nEnter the Time Quantum for Round Robin: ");
    scanf("%d", &tq);

    // --- Menu Loop ---
    do {
        printf("\n\n=============== MENU ===============\n");
        printf("1. FCFS (First Come First Serve)\n");
        printf("2. SJF (Preemptive)\n");
        printf("3. Round Robin\n");
        printf("0. Exit\n");
        printf("======================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // **IMPORTANT: Reset process data from backup before running**
        for (int i = 0; i < n; i++) {
            p[i] = p_orig[i];
        }

        switch (choice) {
            case 1:
                // Call your fcfs function
                fcfs(p, n);
                break;
            case 2:
                // Call your sjfPreemptive function
                sjfPreemptive(p, n);
                break;
            case 3:
                // Call your roundRobin function
                roundRobin(p, n, tq);
                break;
            case 0:
                printf("\nExiting...\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}