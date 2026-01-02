#include <stdio.h>
#include <stdbool.h>

// need = max - allocation  (resources)

//updated resources = available + allocated[Pi]    -allocated means the resources released after the execution of the process if it is safe.

#define MAX 10      // maximum number of processes
#define RESOURCES 3 // maximum number of resources

// Function prototypes
void calculateNeed(int need[MAX][RESOURCES], int max[MAX][RESOURCES], int allot[MAX][RESOURCES], int n, int m);   //calculating the need matrix
bool isSafe(int processes[], int avail[], int max[][RESOURCES], int allot[][RESOURCES], int need[][RESOURCES], int n, int m); 	//check for the process is safe or not;

int main() {
    int n, m, i, j;

    // Input the number of processes and resources
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resources: ");
    scanf("%d", &m);

    int processes[n], max[n][RESOURCES], allot[n][RESOURCES], avail[RESOURCES], need[n][RESOURCES];

    // Input the allocation matrix
    printf("\nEnter allocation matrix:\n");
    for (i = 0; i < n; i++) {
        processes[i] = i;  // Process ID (just for convenience)
        printf("Process P%d: ", i);
        for (j = 0; j < m; j++) {
            scanf("%d", &allot[i][j]);
        }
    }
    
    // Input the maximum matrix
    printf("\nEnter maximum demand matrix:\n");
    for (i = 0; i < n; i++) {
        printf("Process P%d: ", i);
        for (j = 0; j < m; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    // Input the available resources
    printf("\nEnter available resources:\n");
    for (i = 0; i < m; i++) {
        scanf("%d", &avail[i]);
    }

    // Calculate the need matrix
    calculateNeed(need, max, allot, n, m);

    // Check if the system is in a safe state
    if (isSafe(processes, avail, max, allot, need, n, m)) {
        printf("The system is in a SAFE state.\n");
    } else {
        printf("\nThe system is NOT in a SAFE state.\n");
    }

    return 0;
}

// Function to calculate the need matrix  and print it
void calculateNeed(int need[MAX][RESOURCES], int max[MAX][RESOURCES], int allot[MAX][RESOURCES], int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            need[i][j] = max[i][j] - allot[i][j];     //the first formula goes here;
        }
    }
    
    //print the need Matrix
    printf("\nNeed Matrix\n");
    for(int i = 0 ; i < n ; i++){
    	for(int j = 0 ; j < m ; j++){
    		printf("%d ", need[i][j]);
    	}
    	printf("\n");
    }
}

// Function to check if the system is in a safe state
bool isSafe(int processes[], int avail[], int max[][RESOURCES], int allot[][RESOURCES],int need[][RESOURCES], int n, int m) {
    int work[RESOURCES], finish[n], safeSequence[n];

    for (int i = 0; i < m; i++) {
        work[i] = avail[i];
    }

    for (int i = 0; i < n; i++) {
        finish[i] = 0;
    }

    int count = 0;
    while (count < n) {
        bool progressMade = false;

        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                bool canAllocate = true;
                for (int j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) {
                        canAllocate = false;
                        break;
                    }
                }

                if (canAllocate) {
                    for (int j = 0; j < m; j++) {
                        work[j] += allot[i][j];    //here we update the available resources, if it is Safe
                    }
                    safeSequence[count++] = i;
                    finish[i] = 1;
                    progressMade = true;
                }
            }
        }

        if (!progressMade) {
            return false;
        }
    }

    printf("\nSafe Sequence: ");
    for (int i = 0; i < n; i++) {
        printf("P%d ", safeSequence[i]);
        if(i != n - 1){
        	printf("-> ");
        }
    }
    printf("\n");

    return true;
}
