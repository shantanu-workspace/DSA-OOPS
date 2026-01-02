#include<iostream>
#include<queue>
#include<vector>
using namespace std;

void skipA(string p, string up){
    if(up.empty()) {
        cout << p << endl;
        return;
    }

    char ch = up[0];

    if(ch == 'a'){
        skipA(p, up.substr(1));
    } else {
        skipA(p + ch, up.substr(1));
    }
}

int main(){
    skipA("", "bananas");
    return 0;
}