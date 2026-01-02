#include <iostream>
#include <vector>
using namespace std;


bool check(vector<vector<char>> &board, int row, int col, int n){
   // i need to check for same col, row, left diagonal, right diagonal

   // Same column
   for (int i = 0; i < n; i++){
       if (board[i][col] == 'Q'){ // if at any point Queen is present then terminate
           return false;
       }
   }

   // Same row
   for (int i = 0; i < n; i++){
       if (board[row][i] == 'Q'){ // if at any point Queen is present then terminate
           return false;
       }
   }


   // check for left diagonal ->  right(down) to left(up)
   for (int i = row, j = col; (i >= 0 && j >= 0); i--, j--){
       if (board[i][j] == 'Q'){ // if at any point Queen is present then terminate
           return false;
       }
   }


   // check for right diagonal - down to up left(down) to right(up)
   for (int i = row, j = col; (i >= 0 && j < n); i--, j++){
       if (board[i][j] == 'Q'){ // if at any point Queen is present then terminate
           return false;
       }
   }

   return true;
}


void printBoard(vector<vector<char>> board, int n){
   for (int i = 0; i < n; i++){
       cout << "| ";
       for (int j = 0; j < n; j++){
           cout << board[i][j] << " | ";
       }
       cout << endl; // press an enter after printing every subvector;
   }
}


void solve(vector<vector<char>> &board, int row, int n, int &noOfSol){
   if (row == n){
       printBoard(board, n);
       noOfSol++;
       cout << "\n" << endl;
       return;
   }


   for (int i = 0; i < n; i++){
       if (check(board, row, i, n)) {
           // here we are checking column wise;
           board[row][i] = 'Q';


           solve(board, row + 1, n, noOfSol); // recursively check for every row


           // backtrack
           board[row][i] = '*';
       }
   }
}


int main(){
   int cap; // capacity of the board
   cout << "Enter the capacity of Board: ";
   cin >> cap;
   cout << endl;


   int noOfSol = 0; // Printing the number of solutions at the last


   vector<vector<char>> board(cap, vector<char>(cap, '*')); //{ {* * * *}, {* * * *}, {* * * *}, {* * * *} }


   solve(board, 0, cap, noOfSol);
   cout << "There are " << noOfSol << " Solutions." << endl;
   return 0;
}


// Time Complexity => O(N!)  
// Explanation for TC: we are placing N Queens in N rows and N columns such that no two queens threaten each other.
// Space Complexity => O(N x N)
// Explanation for SC: we are using a 2D vector to represent the chessboard, which requires O(N x N) space.
