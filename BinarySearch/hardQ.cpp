//Split Array Largest Sum
class Solution {
public:
    int countSubArrays(vector<int>& nums, int mid){
        long long sum = 0;
        int subArrays = 1;

        for(auto num : nums){
            if(sum + num <= mid){
                sum += num;
            }
            else{
                subArrays++;
                sum = num;
            }
        }
        return subArrays;
    }

    int splitArray(vector<int>& nums, int k) {
        if(k == nums.size()) return *max_element(nums.begin(), nums.end());
        if(k == 1) return accumulate(nums.begin(), nums.end(), 0);

        int low = *max_element(nums.begin(), nums.end());
        int high = accumulate(nums.begin(), nums.end(),0);

        while(low <= high){
            int mid = (low + high) / 2;
            int subarrays = countSubArrays(nums, mid);

            if(subarrays > k){
                low = mid + 1;
            }
            else{
                high = mid - 1;
            }
        }
        return low;
    }
};