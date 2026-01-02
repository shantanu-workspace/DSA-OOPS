#include <stdlib.h>
#include <unistd.h>
#include  <stdio.h>
#include <sys/wait.h>

void bubbleSort(int *arr, int n){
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

void display(int *arr, int n){
    for(int i = 0 ; i < n ; i++){
        printf("%d ", arr[i]);
    } printf("\n");
}

int main(){
    int n ;
    printf("Enter the number of elements of the Array : ");
    scanf("%d", &n);

    //memory allocation
    int *arr = (int *)malloc(n * sizeof(int));
    if(arr == NULL){
        perror("Memory Allocation Failed");
        exit(1);
    }

    printf("\n Enter the %d elements : ", n);
    for(int i = 0 ; i < n ; i++){
        scanf("%d", &arr[i]);
    } 

    printf("[PARENT] Sorting the array using bubble sort. \n");
    bubbleSort(arr, n);
    display(arr, n);

    pid_t pid = fork();

    if(pid < 0){
        printf("Fork Failed Successfully.");
        free(arr);
        exit(1);
    } else if(pid == 0){
        printf("[CHILD] Executing child.c using execve.");

        char **args = (char **)malloc((n + 2) * sizeof(char *));
        if(args == NULL){
            perror("Memory Allocation Failed");
            exit(1);
        }

        //now define the arguments
        args[0] = "./child";

        for(int i = 0 ; i < n ; i++){
            args[i + 1] = (char *)malloc(10 * sizeof(char));
            sprintf(args[i+1], "%d", arr[i]);
        }

        args[n + 1] = NULL;

        //Execute the new program(child.c)
        execve(args[0], args, NULL);

        perror("Execve Failed Successfully.\n");
        exit(1);
    } else {
        wait(NULL);
        printf("[PARENT] Child Process finished. \n");
    }

    free(arr);
    return 0;
}