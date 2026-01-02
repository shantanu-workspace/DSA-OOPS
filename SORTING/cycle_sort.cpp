#include <iostream>
#include <vector>
#include <queue>
using namespace std;

void sort(vector<int>& arr){
    int i = 0;
    
    while(i < arr.size()){
        if(arr[i] != i + 1){
            swap(arr[i], arr[arr[i] - 1]);
        }
        else {
            i++;
        }
    }
}

int main() {
    vector<int> cycle = {3,5,2,4,1};

    sort(cycle);

    for(int i = 0; i < cycle.size(); i++){
        cout<< cycle[i] << " ";
    }

}