#include<iostream>
#include<queue>
#include<vector>
using namespace std;


void fun(int n){
    if(n == 0) return;

    cout << n  << endl;
    fun(n-1);

}

int factorial(int n){
    if( n == 1 ) return 1;

    return n * factorial(n - 1);
}

int sumOfDigits(int n){
    if(n == 0) return 0;

    int toAdd = n % 10;

    return toAdd + sumOfDigits(n / 10);
}

int helper(int n , int digits){
    if(n % 10 == n) return n ;

    int rem = n % 10;

    return rem * (int)(pow(10, digits - 1)) + helper(n / 10, digits - 1);
}

int reverseNum(int n){
    int digits = (int)(log10(n)) + 1;
    return helper(n , digits);
}


int main(){
    //fun(5);


    // int fac = factorial(5);
    // cout << fac << endl;

    // int sum = sumOfDigits(2222);
    // cout << sum << endl;

    int r = reverseNum(12345);
    cout<< r << endl;

    return 0;
}