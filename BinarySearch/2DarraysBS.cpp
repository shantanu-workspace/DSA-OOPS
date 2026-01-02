#include<iostream>
#include<vector>

using namespace std;

void rowColMatrix(vector<vector<int>>& arr, int target){
    int r = 0;
    int c = arr[0].size() - 1;

    while(r < arr.size() && c >= 0){
        if(arr[r][c] == target){
            cout << "[" << r << " " << c << "]" << endl;
            return;
        }

        if(arr[r][c] > target){
            c -= 1;
        } else {
            r += 1;
        }
    }
    cout << "[" << -1 << " " << -1 << "]" << endl;
}

int main() {
    //the condition is that the arr is sorted both row wise and column wise;
    vector<vector<int>> arr = {
        {10, 20, 30, 40},
        {15, 30, 45, 61},
        {20, 40, 60, 80},
        {25, 50, 75, 100}
    };

    rowColMatrix(arr, 100);

    return 0;
}