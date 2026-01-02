#include<unistd.h>
#include<stdio.h>
#include<stdlib.h>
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

//i am doing the child and parent wala code in this and creating a seperate folder for execve part;
int main(){
	int n ;
	printf("Enter number of elements : ");
	scanf("%d", &n);

	int arr[n];
	for(int i = 0 ; i < n ; i++){
		printf("Enter element %d: ", i + 1);
		scanf("%d", &arr[i]);
	}

	pid_t pid = fork();

	if(pid < 0){
		printf("Failed to create child \n");
	} else if (pid == 0){
		//child process
		printf("Child process is sorting the array \n");
		printf("Child Process id : %d , Parent Process id : %d \n", getpid(), getppid());
		quicksort(0, n - 1, arr);

		printf("[Child] Sorted array is : ");
		printfArray(arr, n);
		

		//to demonstrate zombie process
		printf("[Child] Finished.");
		printf("\n");
		exit(0); // child process exits here, thus becoming a zombie until parent reads its status

	} else {
		//parent process
		printf(" Parent Process id : %d \n", getpid());
		quicksort(0, n - 1, arr);

		printf("[Parent] Sorted array is : ");
		printfArray(arr, n);

		sleep(10);
		printf("[Parent] Finished sleeping.\n");
	}
		
		

	return 0;
}

//to make an orphan process: changes in the int main() are :
// only steps : 
// if(pid < 0){
// 		printf("Failed to create child \n");
// 	} else if (pid == 0){
// 		//child process
// 		printf("Child process is sorting the array \n");
// 		printf("Child Process id : %d , Parent Process id : %d \n", getpid(), getppid());
// 		quicksort(0, n - 1, arr);
//	    printf("[Child] Sorted array is : ");
// 		printfArray(arr, n);
// 		sleep(10); // Sleep to ensure parent exits first
// 		printf("[Child] Finished.\n");
// 	} else {
// 		//parent process
// 		printf(" Parent Process id : %d \n", getpid());
// 		quicksort(0, n - 1, arr);
// 		printf("[Parent] Sorted array is : ");
// 		printfArray(arr, n);
// 		printf("[Parent] Finished and exiting.\n");
// 		exit(0); // Parent exits first, making child an orphan
// 	}

