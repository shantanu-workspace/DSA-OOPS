#include <iostream>
#include <vector>
using namespace std;

vector<int> merge(vector<int>& left, vector<int>& right) {
    vector<int> result;
    int i = 0, j = 0;

    // Merge both sorted arrays
    while (i < left.size() && j < right.size()) {
        if (left[i] < right[j]) {
            result.push_back(left[i++]);
        } else {
            result.push_back(right[j++]);
        }
    }

    // Add remaining elements from left
    while (i < left.size()) {
        result.push_back(left[i++]);
    }

    // Add remaining elements from right
    while (j < right.size()) {
        result.push_back(right[j++]);
    }

    return result;
}

vector<int> mergeSort(vector<int>& arr) {
    if (arr.size() <= 1) return arr;

    int mid = arr.size() / 2;
    vector<int> left(arr.begin(), arr.begin() + mid);
    vector<int> right(arr.begin() + mid, arr.end());

    vector<int> sortedLeft = mergeSort(left);
    vector<int> sortedRight = mergeSort(right);

    return merge(sortedLeft, sortedRight);
}

int main() {
    vector<int> arr = {5, 2, 8, 3, 1, 7};
    vector<int> sorted = mergeSort(arr);

    for (int val : sorted) {
        cout << val << " | ";
    }
    cout << endl;

    return 0;
}


