#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void bubbleSort(int arr[], int n)  {
    for(int i = 0 ; i < n - 1 ; i++){
        for(int j = 0 ; j < n - i - 1; j++){
            if(arr[j] > arr[j + 1]){
                //swap the integers
                int temp = arr[j];
                arr[j]= arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void insertionSort(int arr[], int n){
    for(int i = 1 ; i < n ; i++){
        int key = arr[i];
        int j = i - 1;

        while(j >= 0 && arr[j] > key){
            arr[j+1] = arr[j];
            j--;
        }

        arr[j+1] = key;
    }
}

void display(int arr[], int n){
    for(int i = 0 ; i < n; i++){
        printf("%d ", arr[i]);
    } printf("\n");
}

int main(){
    int n;
    printf("Enter the number of elements of the Array: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter the %d elements: ", n);
    for(int i = 0 ; i < n ; i++){
        scanf("%d", &arr[i]);
    }

    pid_t pid = fork();

    if(pid < 0) {
        printf("Fork Failed Successfully");
        printf("Exiting..");
        exit(1);
    } else if(pid == 0) {
        //child process
        printf("[Child] Parent PID | Child PID :: %d : %d\n", getppid(), getpid());
        printf("[Child] Performing Insertion Sort...\n");

        insertionSort(arr, n);
        printf("[Child] Sorted Array : ");
        display(arr , n);

        printf("[Child] Sleeping for 10 seconds. (to show orphan if the parent exists)\n");
        sleep(20);
        printf("[Child] Orphan check , Parent PID: %d\n",  getppid());

        printf("[Child] Exiting the child process....\n");
        

    } else {
        //parent process
        printf("[Parent] Parent PID | Child PID :: %d : %d\n", getpid(), pid);
        printf("[Parent] Performing Bubble Sort.....\n");
        
        bubbleSort(arr, n);
        printf("[Parent] Sorted Array : ");
        display(arr , n);

        printf("[Parent] Waiting for the child to finish to avoid Zombie process. \n");
        wait(NULL);
        printf("[Parent] Exiting immeditely to see orphan.  \n");
        exit(0);
        // printf("[Parent] Child Process Finished...."); 
    }

    return 0;
}

// | Situation  | What you remove | What you add                              | Result                                              |
// | ---------- | --------------- | ----------------------------------------- | --------------------------------------------------- |
// | **Zombie** | `wait(NULL)`    | `sleep(20)` in parent                     | Child finishes but parent alive → **Zombie**        |
// | **Orphan** | `wait(NULL)`    | `exit(0)` in parent, `sleep(20)` in child | Parent dies, child re-parented to init → **Orphan** |


//for orphan;

// else if(pid == 0){
//         // CHILD PROCESS
//         printf("[CHILD] Child Id: %d | Parent Id: %d\n", getpid(), getppid());
//         insertionSort(arr, n);
//         printf("[CHILD] Performing Insertion Sort...\n");
//         printf("[CHILD] Sorted Array: ");
//         display(arr, n);

//         printf("[CHILD] Sleeping for 10 seconds (to wait for parent to exit)...\n");
//         sleep(10);
//         printf("[CHILD] After sleep -> New Parent ID: %d\n", getppid());
//         printf("[CHILD] Exiting child process...\n");
//         exit(0);
//     } 
//     else {
//         // PARENT PROCESS
//         printf("[PARENT] Parent Id: %d | Child Id: %d\n", getpid(), pid);
//         bubbleSort(arr, n);
//         printf("[PARENT] Performing Bubble Sort...\n");
//         printf("[PARENT] Sorted Array: ");
//         display(arr, n);

//         printf("[PARENT] Exiting immediately to make the child orphan.\n");
//         exit(0);
//     }