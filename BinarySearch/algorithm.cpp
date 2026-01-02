#include <iostream>
#include <vector>

using namespace std;


//here I assumed that , the array is sorted in ascending order;
int binarySearch(vector<int> arr, int target){
    int low = 0;
    int high = arr.size() - 1;

    while(low <= high){
        int mid = low + (high - low) / 2; 

        if(arr[mid] == target){
            return mid;
        }

        else if(target < arr[mid]){
            high = mid - 1;
        }

        else {
            low = mid + 1;
        }
    }

    return -1;
}

// For array sorted in descending order;
int binarySearchDesc(vector<int> arr, int target){
    int low = 0;
    int high = arr.size() - 1;

    while(low <= high){
        int mid = low + (high - low) / 2; 

        if(arr[mid] == target){
            return mid;
        }

        else if(target < arr[mid]){
            low = mid + 1;
        }

        else {
            high = mid - 1;
        }
    }

    return -1;
}

//order agnostic binary search : Order Agnostic means - we dont know in what order
//                                                      array is sorted;
int binarySearchAgnostic(vector<int> arr, int target){
    int low = 0;
    int high = arr.size() - 1;

    bool isAsc = arr[low] < arr[high];

    while(low <= high){
        int mid = low + (high - low) / 2; 

        if(arr[mid] == target){
            return mid;
        }

        if(isAsc){
            if(target < arr[mid]){
                high = mid - 1;
            }

            else {
                low = mid + 1;
            }

        } else {
            if(target < arr[mid]){
                low = mid + 1;
            }

            else {
                high = mid - 1;
            }
        }
    }

    return -1;
}

int main(){
    vector<int> nums = {2, 3, 7, 9, 10, 16, 56, 100};
    vector<int> nums2 = {99,88,74,8,4,1,-1};

    int index = binarySearchAgnostic(nums, 16);

    cout << index << endl;

    return 0;
}

