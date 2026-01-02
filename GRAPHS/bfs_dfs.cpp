#include <iostream>
#include "bits/stdc++.h"
using namespace std;


//So consider that the graph is 0 indexed and is stored in adj list

//bfs
class Solution {
  public:
    // Function to return Breadth First Traversal of given graph.
    vector<int> bfs(vector<vector<int>> &adj) {  //adj : {{1,2}, {0,3}, {0}, {1}}
        // Code here
        int n = adj.size();
        int vis[n] = {0};
        vis[0] = 1;
        
        queue<int> q;
        q.push(0);
        
        vector<int> ans;
        
        while(!q.empty()){
            int node = q.front();
            q.pop();
            
            ans.push_back(node);
            
            for(auto it : adj[node]){
                if(!vis[it]){
                    vis[it] = 1;
                    q.push(it);
                }
            }
        }
        
        return ans;
    }
};


//dfs
class Solution {
  public:
    void dfsTraversal(int node, int &vis[], vector<vector<int>>& adj, vector<int>& ls){
        //vis array should be passed by reference
        vis[node] = 1;
        ls.push_back(node);
        
        for(auto it : adj[node]){
            if(!vis[it]){
                dfsTraversal(it, vis, adj, ls);
            }
        }
    } //the bug was here, I was not passing vis by reference
    
    vector<int> dfs(vector<vector<int>>& adj) {
        // Code here
        int start = 0;
        int n = adj.size();
        int vis[n] = {0};
        
        vector<int> ls;
        dfsTraversal(start, vis, adj, ls);
        
        return ls;
    }
};
