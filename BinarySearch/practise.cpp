#include<iostream>
#include<vector>

using namespace std;

int findPivotIndex(vector<int>& arr){
    int low = 0 , high = arr.size() - 1;

    while(low < high){
        int mid = low + (high - low )/2;

        if(arr[low] < arr[high]) return high;
        else if(arr[low] < arr[mid]){
            low = mid;
        } else {
            high = mid - 1;
        }
    }

    return low;
}

int main(){
    vector<int> arr = {5,1,2,3,4};

    cout << findPivotIndex(arr) << endl;
    
    return 0;
}