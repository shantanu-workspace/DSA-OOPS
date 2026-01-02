// LEETCODE HARD : 1095

/**
 * // This is the MountainArray's API interface.
 * // You should not implement it, or speculate about its implementation
 * class MountainArray {
 *   public:
 *     int get(int index);
 *     int length();
 * };
 */ 

class Solution {
public:
    //Order Agnostic Binary Search : 
    int binarySearchAgnostic(MountainArray& mountainArr, int target, int low , int high) {

        bool isAsc = mountainArr.get(low) < mountainArr.get(high);

        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (mountainArr.get(mid) == target) {
                return mid;
            }

            if (isAsc) {
                if (target < mountainArr.get(mid)) {
                    high = mid - 1;
                }

                else {
                    low = mid + 1;
                }

            } else {
                if (target < mountainArr.get(mid)) {
                    low = mid + 1;
                }

                else {
                    high = mid - 1;
                }
            }
        }

        return -1;
    }

    int findInMountainArray(int target, MountainArray& mountainArr) {
        //Find Peak Element (162)
        int start = 0;
        int end = mountainArr.length() - 1;

        while (start < end) {
            int mid = start + (end - start) / 2;

            if (mountainArr.get(mid) < mountainArr.get(mid + 1)) {
                start = mid + 1;
            } else {
                end = mid;
            }
        }

        // now we have the peak element's index i.e. (start).
        int asc = binarySearchAgnostic(mountainArr, target, 0, start);
        int desc = binarySearchAgnostic(mountainArr, target, start + 1, mountainArr.length() - 1);
        
        if(asc != -1 && desc != -1){
            return min(asc , desc);
        }
        else if(desc == -1){
            return asc;
        }
        else if(asc == -1) {
            return desc;
        }

        return -1;
    }
};