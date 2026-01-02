int findPivotElement(vector<int> arr){
    int low = 0; 
    int high = arr.size() - 1;

    while(low <= high){
        int mid = low + (high - low) / 2;

        //case 1
        if(mid < high && arr[mid] > arr[mid + 1]){
            return mid;
        }

        //case 2 
        if(mid > low && arr[mid] < arr[mid - 1]){
            return mid - 1;
        }

        //case 3
        if(arr[mid] <= arr[low]){
            high = mid - 1;
        }

        //case 4
        if(arr[mid] > arr[low]){
            low = mid + 1;
        }
    }

    return -1;
}

int binarySearch(vector<int> arr, int target, low , high){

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

int rotatedBinarySearch(vector<int> arr , int target){
    
    int pivot = findPivotElement(arr);

    if(pivot == -1){
        //if the array is not rotated
        binarySearch(arr, target , 0 , arr.size() - 1);
    }

    if(arr[pivot] == target) return pivot;

    if(arr[0] <= target) binarySearch(arr, target, 0, pivot - 1);
    else{
        binarySearch(arr, target, pivot + 1, arr.size() - 1);
    }
}




//RECURSIVE WAY:
class Solution {
public:
    int search(vector<int>& arr, int target, int s, int e){
        if(s > e) return -1;

        int m = s + (e - s) / 2;

        if(arr[m] == target) return m;

        if(arr[s] <= arr[m]){
            if(arr[s] <= target && target <= arr[m]){
                return search(arr, target , s, m - 1);
            } else {
                return search(arr, target , m + 1, e);
            }
        }

        if(target >= arr[m] && target <= arr[e]){
            return search(arr, target, m + 1, e);
        } 

        return search(arr, target, s, m - 1);
    }

    int search(vector<int>& arr, int target) {
        return search(arr, target, 0, arr.size() - 1);       
    }
};

