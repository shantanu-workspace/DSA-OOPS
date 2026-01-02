
//Without Duplicates
class Solution {
public:
    int findPivotElement(const vector<int>& arr) {
        int low = 0;
        int high = arr.size() - 1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            // case 1
            if (mid < high && arr[mid] > arr[mid + 1]) {
                return mid;
            }

            // case 2
            if (mid > low && arr[mid] < arr[mid - 1]) {
                return mid - 1;
            }

            // case 3
            if (arr[mid] <= arr[low]) {
                high = mid - 1;
            }
            // case 4
            else {
                low = mid + 1;
            }
        }

        return -1;
    }

    int binarySearch(const vector<int>& arr, int target, int low, int high) {
        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (arr[mid] == target) return mid;

            if (target < arr[mid]) high = mid - 1;
            else low = mid + 1;
        }

        return -1;
    }

    int search(vector<int>& arr, int target) {
        int pivot = findPivotElement(arr);

        if (pivot == -1) {
            // not rotated
            return binarySearch(arr, target, 0, arr.size() - 1);
        }

        if (arr[pivot] == target)
            return pivot;

        if (arr[0] <= target)
            return binarySearch(arr, target, 0, pivot - 1);

        return binarySearch(arr, target, pivot + 1, arr.size() - 1);
    }
};





//With Duplicates

