#include<iostream>
#include<queue>
#include<vector>
using namespace std;

void subseq(string p, string up){
    if(up.empty()){
        cout << p << " ";
        return;
    }

    char ch = up[0];

    subseq(p + ch , up.substr(1));  //take
    subseq(p , up.substr(1));   //ignore
}

vector<string> subseqList(string p, string up){
    if(up.empty()){
        vector<string> list;
        list.push_back(p);
        return list;
    }

    char ch = up[0];

    vector<string> left = subseqList(p + ch , up.substr(1));  //take
    vector<string> right = subseqList(p , up.substr(1));   //ignore

    left.insert(left.end(), right.begin(), right.end());

    return left;
}

void obtainNoOnDice(string p, int up){
    if(up == 0){
        cout << p << endl;
        return;
    }

    for(int i = 1 ; i <= 6 && i <= up; i++){
        obtainNoOnDice(p + (char) (i + '0') , up - i);
    }
}

vector<string> obtainNoOnDice(string p, int up){
    if(up == 0){
        return {p};
    }

    vector<string> res;

    for(int i = 1 ; i <= 6 && i <= up; i++){
        vector<string> sub = obtainNoOnDice(p + (char) (i + '0') , up - i);
        res.insert(res.end(), sub.begin(), sub.end());
    }

    return res;
}

int main(){

    //subseq("", "abc");

    // vector<string> result = subseqList("", "abc");

    // for(int i = 0 ; i< result.size(); i++ ){
    //     cout << result[i] << " ";       
    // }

    obtainNoOnDice("", 4);
    return 0;
}