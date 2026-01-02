// User function Template for C++

class Solution {
  public:
    vector<int> bellmanFord(int V, vector<vector<int>>& edges, int src) {
        // Bellman Ford Algorithm;
        vector<int>dist(V, 1e8);
        dist[src] = 0;
        
        for(int i = 0 ; i < V - 1; i++){  
            for(auto it : edges){
                int u = it[0];
                int v = it[1];
                int wt = it[2];
                
                if(dist[u] != 1e8 && dist[u] + wt < dist[v]){
                    dist[v] = dist[u] + wt;
                }
            }
        }
        
        //Nth relaxation to check if there is any negative cycle
        for(auto it : edges){
            int u = it[0];
            int v = it[1];
            int wt = it[2];
            
            if(dist[u] != 1e8 && dist[u] + wt < dist[v]){
                return {-1};
            }
        }
        
        return dist;
        
    }

    vector<int> bellFordDP(int V, vector<vector<int>>& edges, int src) {
        //DP Approach
        vector<vector<int>>dp(V, vector<int>(V, 1e8));
        dp[0][src] = 0;
        for(int i = 1; i < V; i++){
            for(auto it : edges){
                int u = it[0];
                int v = it[1];
                int wt = it[2];
                
                if(dp[i-1][u] != 1e8 && dp[i-1][u] + wt < dp[i][v]){
                    dp[i][v] = dp[i-1][u] + wt;
                }
            }
        }
        if(dp[V-1] == dp[V-2]){
            vector<int>ans(V, 1e8);
            for(int i = 0; i < V; i++){
                ans[i] = dp[V-1][i];
            }
            return ans;
        }
        return {-1};
        
    }
};

int main() {
    int V, E;
    cin >> V >> E;
    vector<vector<int>> edges;
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        edges.push_back({u, v, w});
    }
    int src;
    cin >> src;
    Solution obj;
    vector<int> dist = obj.bellmanFord(V, edges, src);
    if (dist.size() == 1 && dist[0] == -1) {
        cout << "Negative weight cycle detected" << endl;
    } else {
        for (int i = 0; i < V; i++) {
            if (dist[i] == 1e8) {
                cout << "INF ";
            } else {
                cout << dist[i] << " ";
            }
        }
        cout << endl;
    }
    return 0;
}
