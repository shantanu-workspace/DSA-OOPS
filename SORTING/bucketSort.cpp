#include <iostream>
#include <vector>
#include <array>
#include <queue>
using namespace std;

void bucketSort(float arr[], int size){
    //step 1 : create the buckets of size n
    vector<vector<float>> bucket(size, vector<float> ());

    //step 2 : Insert elements in the bucket
    for(int i = 0 ; i < size; i++){
        int index = arr[i] * size ;   //Main formulae
        bucket[index].push_back(arr[i]);
    }

    //step 3 : Sort the indivisual buckets
    for(int i = 0 ; i < size ; i++){
        if(!bucket.empty()){
            sort(bucket[i].begin(), bucket[i].end());
        }
    }

    //step 4 : Combine all the bucket elements
    int k = 0 ;
    for(int i = 0 ;i < size; i++){
        for(int j = 0 ; j < bucket[i].size(); j++){
            arr[k++] = bucket[i][j];
        }
    }
}

int main(){
    float arr[] = {0.13, 0.45, 0.12, 0.89, 0.75, 0.63, 0.85, 0.39};
    int size = sizeof(arr) / sizeof(arr[0]);

    bucketSort(arr, 8);

    for(int i = 0 ; i < size; i++){
        cout << arr[i] << " " ;
    }

    return 0;
}