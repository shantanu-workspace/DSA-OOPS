#include<iostream>
#include<queue>
#include<vector>
using namespace std;

vector<int> bfs(Node* root){
    if(root == nullptr){
        return {};
    }

    queue<Node*> q;
    vector<int> ans;

    q.push(root);

    while(!q.empty()){
        Node* node = q.front();
        q.pop();

        ans.push_back(node -> val);

        if(node -> left) {
            q.push(node -> left);
        } 
        if(node -> right) {
            q.push(node -> right);

        } 
    }

    return ans;
}

// other version of bfs
vector<vector<int>> levelOrder(Node* root) {
    vector<vector<int>> result;
    if (!root) return result;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        int levelSize = q.size();
        vector<int> currentLevel;

        for (int i = 0; i < levelSize; ++i) {
            Node* node = q.front();
            q.pop();
            currentLevel.push_back(node->val);

            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }

        result.push_back(currentLevel);
    }

    return result;
}
