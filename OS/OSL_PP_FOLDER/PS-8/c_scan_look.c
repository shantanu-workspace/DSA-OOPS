#include <stdlib.h>
#include <unistd.h>
#include  <stdio.h>
#include <math.h>

#define MAX 500

void bubbleSort(int arr[], int n){
    for(int i =0 ; i < n - 1; i++){
        for(int j = 0 ; j < n - i - 1; j++){
            //swap j and j + 1;
            if(arr[j] > arr[j + 1]){
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int cscan(int requests[], int head, int n){
    bubbleSort(requests, n);
    int total_movement = 0, index;

    //partioning the requests 
    for(index = 0 ; index < n ; index++){
        if(requests[index] > head){
            break;
        }
    }

    //main logic
    printf("C-SCAN Sequence. \n");
    for(int i = index ; i < n ; i++){
        printf("%d -> ", requests[i]);
        total_movement += abs(requests[i] - head);
        head = requests[i];
    } printf("499 -> 0(jump) -> ");

    // move to end (499) then jump to 0
    total_movement += (MAX - 1 - head);
    total_movement += MAX - 1;  //499 to 0
    head = 0;

    for(int i = 0 ; i < index ; i++){
        printf("%d -> ", requests[i]);
        total_movement += abs(requests[i] - head);
        head = requests[i];
    } printf("END. \n");

    return total_movement;
}

int clook(int requests[], int head, int n){
    bubbleSort(requests, n);
    int total_movement = 0, index;

    //partioning the requests 
    for(index = 0 ; index < n ; index++){
        if(requests[index] > head){
            break;
        }
    }

     //main logic
    printf("C-LOOK Sequence. \n");
    for(int i = index ; i < n ; i++){
        printf("%d -> ", requests[i]);
        total_movement += abs(requests[i] - head);
        head = requests[i];
    }

    // jump directly to lowest pending request
    if(index > 0){
        total_movement += abs(head - requests[0]);
        head = requests[0];
    }

    for(int i = 0 ; i < index ; i++){
        printf("%d -> ", requests[i]);
        total_movement += abs(requests[i] - head);
        head = requests[i];
    } printf("END. \n");

    return total_movement;
}

int main(){
    int head = 85;
    int requests[] = {10, 229, 39, 400, 18, 145, 120, 480, 20, 250};
    int n = sizeof(requests) / sizeof(requests[0]);

    printf("Disk Scheduling Algorithms. C-SCAN vs C-LOOK \n");
    printf("--------------------------------------------");
    printf("Total Cylinders 0-499.\n");
    printf("Current Head Position : %d\n" , head);
    printf("Pending Requests : ");
    for(int i = 0 ; i < n ; i++) printf("%d ", requests[i]);
    printf("\n\n");

    int totalCSCAN = cscan(requests, head, n);
    int totalCLOOK = clook(requests, head, n);

    float avgCSAN = (float)totalCSCAN / n;
    float avgCLOOK = (float)totalCLOOK / n;

    printf("\n------------------------------------------------\n");
    printf("Total Head Movement (C-SCAN): %d\n", totalCSCAN);
    printf("Average Seek Distance (C-SCAN): %.2f\n", avgCSAN);
    printf("Total Head Movement (C-LOOK): %d\n", totalCLOOK);
    printf("Average Seek Distance (C-LOOK): %.2f\n", avgCLOOK);
    printf("------------------------------------------------\n");

    if(avgCLOOK < avgCSAN) printf("C-LOOK Performed Better than C-SCAN Algorithm.\n");
    else printf("C-SCAN Performed Better than C-LOOK Algorithm.\n");

    return 0;
}