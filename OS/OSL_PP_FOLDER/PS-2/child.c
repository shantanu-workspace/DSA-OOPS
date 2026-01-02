#include <stdlib.h>
#include <unistd.h>
#include  <stdio.h>
#include <sys/wait.h>

int binarySearch(int *arr, int key , int n){
    int low = 0 , high = n - 1;

    while(low <= high){
        int mid = (low + high) / 2;

        if(arr[mid] == key){
            return mid;
        } else if (key < arr[mid]){
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    } 
    
    return -1;
}

void display(int *arr, int n){
    for(int i = 0 ; i < n ; i++){
        printf("%d ", arr[i]);
    } printf("\n");
}

int main(int argc, char *argv[]){
    if(argc < 2) {
        printf("[CHILD] No elements recieved from Parent.\n");
        return 1;
    }

    //reverse engineering
    int n = argc - 1;
    int *arr = (int *)malloc(n * sizeof(int));
    if(arr == NULL){
        perror("Memory Allocation Failed");
        exit(1);
    }

    for(int i = 1 ; i < argc ; i++){
        arr[i - 1] = atoi(argv[i]);
    }

    printf("[CHILD] Recieved Sorted array : ");
    display(arr, n);

    int key;
    printf("[CHILD] Enter the element to search : ");
    scanf("%d" , &key);
    printf("\n");

    int ans = binarySearch(arr, key, n);
    if(ans ==  -1){
        printf("[CHILD] Element Not Found.\n");
    } else {
        printf("[CHILD] Element found at position %d in the array. (0-index array)\n", ans);
    }

    free(arr);
    return 0;
}