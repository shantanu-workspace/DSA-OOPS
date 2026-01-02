#include <stdio.h>

// Structure for a process
struct Process {
    int pid;
    int arrivalTime;
    int burstTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
    int isCompleted;
};

// Function to implement SJF (Non-preemptive)
void sjf(struct Process p[], int n){
    int currentTime = 0, completed = 0;
    while (completed < n){
        int idx = -1;
        int minBT = 9999;

        // Select process with shortest burst time among arrived processes
        for(int i = 0; i < n; i++){
            if (p[i].arrivalTime <= currentTime && p[i].isCompleted == 0){
                if (p[i].burstTime < minBT){
                    minBT = p[i].burstTime;
                    idx = i;
                }
            }
        }

        if(idx != -1){
            p[idx].completionTime = currentTime + p[idx].burstTime;
            p[idx].turnaroundTime = p[idx].completionTime - p[idx].arrivalTime;
            p[idx].waitingTime = p[idx].turnaroundTime - p[idx].burstTime;
            p[idx].isCompleted = 1;
            currentTime = p[idx].completionTime;
            completed++;
        } else {
            currentTime++;
        }
    }

    printf("\n--- SJF (Non-preemptive) Scheduling ---\n");
    printf("PID\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrivalTime, p[i].burstTime,
               p[i].completionTime, p[i].turnaroundTime, p[i].waitingTime);
    }
}

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    // Input arrival and burst time
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival Time and Burst Time for Process %d: ", i + 1);
        scanf("%d %d", &p[i].arrivalTime, &p[i].burstTime);
        p[i].isCompleted = 0;
    }

    // Run SJF
    sjf(p, n);

    return 0;
}

// #include <stdio.h>

// struct Process {
//     int id;
//     int arrival_time;
//     int burst_time;
//     int remaining_time;
//     int completion_time;
//     int waiting_time;
//     int turnaround_time;
// };

// int main() {
//     int n, time_quantum;
//     printf("Enter number of processes: ");
//     scanf("%d", &n);

//     struct Process p[n];
//     for (int i = 0; i < n; i++) {
//         p[i].id = i + 1;
//         printf("Enter arrival time and burst time for process P%d: ", i + 1);
//         scanf("%d%d", &p[i].arrival_time, &p[i].burst_time);
//         p[i].remaining_time = p[i].burst_time;
//     }

//     printf("Enter time quantum: ");
//     scanf("%d", &time_quantum);

//     int time = 0, completed = 0;
//     int queue[n * 10], front = 0, rear = 0;
//     int visited[n];
//     for (int i = 0; i < n; i++) visited[i] = 0;

//     // For Gantt chart
//     int gantt_process[100], gantt_time[101];
//     int gantt_index = 0;

//     // Ready queue snapshots
//     int ready_queue_snapshot[100][n], rq_lengths[100];

//     // Add first arrived processes
//     for (int i = 0; i < n; i++) {
//         if (p[i].arrival_time == 0) {
//             queue[rear++] = i;
//             visited[i] = 1;
//         }
//     }

//     while (completed < n) {
//         if (front == rear) {
//             time++;
//             for (int i = 0; i < n; i++) {
//                 if (p[i].arrival_time <= time && visited[i] == 0) {
//                     queue[rear++] = i;
//                     visited[i] = 1;
//                 }
//             }
//             continue;
//         }

//         int idx = queue[front++];

//         // Save current time and process for Gantt chart
//         gantt_process[gantt_index] = idx;
//         gantt_time[gantt_index] = time;

//         // Save ready queue before execution
//         int snap_len = 0;
//         for (int i = front; i < rear; i++) {
//             if (queue[i] != idx && p[queue[i]].remaining_time > 0) {
//                 ready_queue_snapshot[gantt_index][snap_len++] = queue[i];
//             }
//         }
//         rq_lengths[gantt_index] = snap_len;
//         gantt_index++;

//         int exec_time = (p[idx].remaining_time < time_quantum) ? p[idx].remaining_time : time_quantum;
//         time += exec_time;
//         p[idx].remaining_time -= exec_time;

//         // Add newly arrived processes
//         for (int i = 0; i < n; i++) {
//             if (p[i].arrival_time <= time && visited[i] == 0) {
//                 queue[rear++] = i;
//                 visited[i] = 1;
//             }
//         }

//         if (p[idx].remaining_time > 0) {
//             queue[rear++] = idx; // Re-add current process
//         } else {
//             p[idx].completion_time = time;
//             p[idx].turnaround_time = p[idx].completion_time - p[idx].arrival_time;
//             p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
//             completed++;
//         }
//     }

//     gantt_time[gantt_index] = time;

//     float total_waiting = 0, total_turnaround = 0;
//     printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");
//     for (int i = 0; i < n; i++) {
//         printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i].id, p[i].arrival_time, p[i].burst_time,
//                p[i].completion_time, p[i].turnaround_time, p[i].waiting_time);
//         total_waiting += p[i].waiting_time;
//         total_turnaround += p[i].turnaround_time;
//     }

//     printf("\nAverage Waiting Time = %.2f", total_waiting / n);
//     printf("\nAverage Turnaround Time = %.2f\n", total_turnaround / n);

//     // Gantt Chart
//     printf("\nGantt Chart:\n\n");
//     printf("----------------------------------------------\n");
//     for (int i = 0; i < gantt_index; i++) {
//         printf("| P%d ", p[gantt_process[i]].id);
//     }
//     printf("|\n");
//     printf("----------------------------------------------\n");
//     for (int i = 0; i <= gantt_index; i++) {
//         printf("%-4d ", gantt_time[i]);
//     }
//     printf("\n");

//     return 0;
// }   //this code is for : Round Robin CPU Scheduling with Gantt Chart and Ready Queue Snapshots


