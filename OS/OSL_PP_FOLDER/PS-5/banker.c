#include <stdio.h>
#include <stdbool.h>

#define MAX 10
#define RESOURCES 10

void calculateNeed(int need[MAX][RESOURCES], int alloc[MAX][RESOURCES], int max[MAX][RESOURCES], int n , int m){
    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < m ; j++){
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }
}

bool isSafe(int avail[], int need[][RESOURCES], int alloc[][RESOURCES], int max[][RESOURCES], int n , int m){
    int count = 0;
    int work[RESOURCES];
    int safeSeq[MAX];
    bool finish[MAX] = {false};

    for(int i = 0 ; i < m ; i++) {
        work[i] = avail[i];
    }

    while(count < n){
        bool progressMade = false;

        for(int i = 0 ; i < n; i++){
            if(!finish[i]){
                int j;
                for(j = 0 ; j < m ; j++){
                   if(need[i][j] > work[j]) {
                        break;
                   }
                }

                if(j == m){
                    for(int k = 0 ; k < m ; k++){
                        work[k] += alloc[i][k];
                    }
                    safeSeq[count++] = i;
                    finish[i] = true;
                    progressMade = true;
                }
            }
        }

        if(!progressMade){
            return false;
        }
    }

    printf("\nSafe Sequence : ");
    for(int i = 0 ; i < n ; i++){
        printf("P%d", safeSeq[i]);
        if(i != n - 1) printf(" -> ");
    } printf("\n");

    return true;
}

int main(){
    FILE *file = fopen("state.txt", "r");
    if(file == NULL){
        printf("Error: Could not open file.");
        return 1;
    }

    int n, m;
    fscanf(file, "%d %d", &n, &m);

    int avail[RESOURCES], alloc[MAX][RESOURCES], need[MAX][RESOURCES], max[MAX][RESOURCES];

    //Read allocation matrix
    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < m ; j++){
            fscanf(file, "%d", &alloc[i][j]);
        }
    }

    //Read max matrix
    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < m ; j++){
            fscanf(file, "%d", &max[i][j]);
        }
    }

    //Read Available Resources
    for(int i = 0 ; i < m ; i++){
        fscanf(file, "%d", &avail[i]);
    }

    fclose(file);

    calculateNeed(need, alloc, max, n, m);

    printf("\n--- Current System State ---\n");
    printf("\nAllocation Matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            printf("%d ", alloc[i][j]);
        printf("\n");
    }

    printf("\nMaximum Matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            printf("%d ", max[i][j]);
        printf("\n");
    }

    printf("\nAvailable Resources:\n");
    for (int i = 0; i < m; i++)
        printf("%d ", avail[i]);
    printf("\n");

    printf("\nNeed Matrix:\n");
    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < m ; j++){
            printf("%d ", need[i][j]);
        } printf("\n");
    }

    if(isSafe(avail, need, alloc, max, n , m)){
        printf("SYSTEM IN SAFE STATE.\n");
    } else {
        printf("SYSTEM IN UN-SAFE STATE.\n");
    }

    //GRANT REQUESTS
    // to grant request : Check if request <= need , Check if request <= available
    int reqProcess, request[RESOURCES];
    printf("\nEnter the process making the request(0 - %d) : ", n-1);
    scanf("%d", &reqProcess);
    printf("\nEnter the Requested Resources(%d values): ", m);
    for (int i = 0; i < m; i++)
        scanf("%d", &request[i]);

    for(int i = 0 ; i < m ; i++){
        if(request[i] > need[reqProcess][i]){
            printf("Requested Resources are Greater than the claim.\n");
            return 0;
        }
    }

    for(int i = 0 ; i < m ; i++){
        if(request[i] > avail[i]){
            printf("Requested Resources are not Available.\n");
            return 0;
        }
    }

    //try allocating temporarily
    for(int i = 0 ; i < m ; i++){
        avail[i] -= request[i];
        need[reqProcess][i] -= request[i];
        alloc[reqProcess][i] += request[i];
    }

    //check if safe again
    if(isSafe(avail, need, alloc, max, n , m)){
        printf("REQUEST GRANTED.\n");
    } else {
        printf("REQUEST NOT-GRANTED.\n");
    }

    return 0;
}

//Process: 2
// Request: 0 0 1 0  , to grant the request

