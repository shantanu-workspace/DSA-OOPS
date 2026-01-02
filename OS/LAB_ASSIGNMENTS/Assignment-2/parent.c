#include<unistd.h>
#include<stdlib.h>
#include<stdio.h>
#include<sys/types.h>
#include<sys/wait.h>

void swap(int* a, int* b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int low, int high, int arr[]){
    int pivot = arr[high];
    int i = low - 1;

    for(int j = low ; j < high ; j++){
        if(arr[j] < pivot){
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i +1], &arr[high]);
    return i + 1;
}

void quicksort(int low , int high, int arr[]){
    if(low < high){
        int pi = partition(low, high, arr);
        quicksort(low , pi - 1, arr);
        quicksort(pi + 1 , high, arr);
    }
}

void printfArray(int arr[], int n){
    for(int i = 0 ; i < n ; i++){
        printf("%d ", arr[i]);
    } 
    printf("\n");
}

int main(){
    int n; 
    printf("Enter number of elements : ");
    scanf("%d", &n);

    int arr[n];
    for(int i = 0 ; i < n ; i++){
        printf("Enter element %d: ", i + 1);
        scanf("%d", &arr[i]);
    }

    //sort in the parent process
    printf("Array in parent process after sorting : ");
    quicksort(0, n - 1, arr);
    printfArray(arr, n);

    pid_t pid = fork();

    if(pid == 0){
        //child process
        char * args[n + 2];
        args[0] = "./child";

        for(int i = 0 ; i < n ; i++){
            char* num = malloc(10);
            sprintf(num, "%d", arr[i]);
            args[i + 1] = num;
        }

        args[n + 1] = NULL;

        if(execve("./child", args, NULL) == -1){
            printf("Error in execv \n");
        } 
    } else {
        wait(NULL);
        printf("Parent: Child finished its execution \n");
    }

    return 0;
    
}