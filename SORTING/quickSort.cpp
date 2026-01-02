
#include <iostream>
#include <vector>
#include <utility>
using namespace std;


int partition(int arr[], int low , int high){
    int pivot = arr[high];
    int i = low - 1;

    for(int j = low ; j < high; j++){
        if(arr[j] < pivot){
            i++;
            swap(arr[j], arr[i]);
        }
    }

    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high){
    if(low < high){
        int pi = partition(arr, low, high);
        quickSort(arr, low , pi - 1);
        quickSort(arr, pi + 1 , high);
    }
}


void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
}

int main(){
    int arr[] = {10, 7, 8, 9, 1, 5};
    int k = 3;

    //i want to sort array in ascending order upto kth index and rest should be sorted in descending order

    quickSort(arr, 0, 5);

    printArray(arr, 6);


    return 0;
}