#include<iostream>
#include<queue>
#include<vector>
using namespace std;

bool linearSearch(vector<int> nums, int target, int index){
    if(index == nums.size()) return false;

    if(nums[index] == target) return true;

    return linearSearch(nums, target, index + 1);
}

int main(){
    vector<int> arr = { 1,2,5,7,9 };

    cout << linearSearch(arr, 17, 0) << endl;
}