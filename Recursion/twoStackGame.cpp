#include<iostream>
#include<queue>
#include<vector>
using namespace std;

class GameOfTwoStacks{
    public int twoStacks(int maxSum, vector<int> a, vector<int> b) {
        return game(maxSum , a , b, 0, 0) - 1;
    }

    private int game(int x, vector<int> a, vector<int> b, int sum , int count){
        if(sum > x){
            return count;
        }
 
        if(a.size() == 0 || b.size() == 0) return count;

        int left = game(x , copy(a + 1, a + a.length, a), b, sum + a[0], count + 1);
        int right = game(x , a, copy(b + 1, b + b.length, b), sum + b[0], count + 1);

        return max(left, right);
    }
}

int main(){
    

    int 
}