#include <iostream>
#include <vector>
using namespace std;

void getSubset(int currSum, int ind,  vector<int> elements, vector<int>& sol, int M, int n){
  if(currSum == M){
    cout << "{ ";
    for(int i = 0 ; i < sol.size(); i++){
      cout << sol[i] << " ";
    } cout << " }\n";
  
    return;
  }
  
  if(currSum > M || ind == n ) return;
  
  sol.push_back(elements[ind]);
  getSubset(currSum + elements[ind], ind + 1, elements, sol, M, n);
  
  //backtrack
  sol.pop_back();
  getSubset(currSum, ind + 1, elements, sol, M, n);
  
}

int main(){
  vector<int> sol;
  vector<int> elements = {5, 7, 20, 18, 10, 12};
  int n = 6;
  int M = 35;  //max capacity

  cout << "Capacity is : " << M << endl;
  cout << "The subsets that sums upto the capacity are: \n";

  getSubset(0, 0, elements, sol , M, n);
  

  return 0;
}

// Time Complexity: exponential 2 ^ n, space complexity: O(N)