#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        int low = 0 ;
        int high = nums.size() - 1;

        if(target < nums[0]) return 0;
        if(target > nums[high]) return high + 1;

        while(low <= high){
            int mid = (low + high) / 2;

            if(nums[mid] == target) return mid;
            else if(nums[mid] > target){
                high = mid - 1;
            }
            else {
                low = mid + 1;
            }
        }
        return low;
    }

    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int m = matrix.size();
        int n = matrix[0].size();

        if(target > matrix[m-1][n-1] || target < matrix[0][0]) return false;

        for(int i = 0 ; i < m ; i++){
            if(matrix[i][n-1] >= target){
                int low = 0;
                int high = n - 1;

                while(low <= high){
                    int mid = (low + high) / 2;

                    if(matrix[i][mid] == target){
                        return true;
                    } 
                    else if(matrix[i][mid] < target){
                        low = mid + 1;
                    } 
                    else {
                        high = mid - 1;
                    }
                }
                return false;
            }
        }
        return false;
    }

    //TC: 
};



int main() {
    Solution sol;
    vector<int> nums = {-1, 0, 2, 4, 6, 8};
    int target = 3;
    cout << sol.searchInsert(nums, target) << endl;
    return 0;
// Alternate formula for mid = low + (high - low) / 2; to prevent overflow.
}