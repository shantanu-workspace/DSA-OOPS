// Input: V = 3, edges[][] = [[0, 1, 1], [1, 2, 3], [0, 2, 6]], src = 2
// Output: [4, 3, 0]

class Solution {
  public:
    // Step 1: Construct the adjacency list
    vector<vector<pair<int, int>>> constructList(int V, vector<vector<int>> &edges){
        vector<vector<pair<int,int>>> adjList(V);

        for(int i = 0 ; i < edges.size(); i++){
            int from = edges[i][0];
            int to = edges[i][1];
            int wt = edges[i][2];

            adjList[from].push_back({to, wt});
            adjList[to].push_back({from, wt});
        }
        return adjList;
    }
    
    // Step 2: Dijkstra's Algorithm
    vector<int> dijkstra(int V, vector<vector<int>> &edges, int src) {
        vector<vector<pair<int,int>>> adjList = constructList(V, edges);

        vector<int>dist(V, 1e9);

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        dist[src] = 0;
        pq.push({0, src});

        while(!pq.empty()){
            int dis = pq.top().first;
            int node = pq.top().second;

            for(auto it : adjList[node]){
                int newNode = it.first;
                int plusDis = it.second;

                if(dis + plusDis < dist[newNode]){
                   dist[newNode] = dis + plusDis;
                   pq.push({dist[newNode], newNode}); 
                }
            }
        }
        return dist;
    }
};


//FIND SHORTEST PATH IN WEIGHTED UNDIRECTED GRAPH
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>

using namespace std;

class Solution {
private:
    vector<vector<pair<int, int>>> buildAdjList(int n, vector<vector<int>>& edges) {
        vector<vector<pair<int, int>>> adj(n + 1); // 1-based indexing
        for (auto& e : edges) {
            adj[e[0]].emplace_back(e[1], e[2]);
            adj[e[1]].emplace_back(e[0], e[2]); // undirected
        }
        return adj;
    }

public:
    vector<int> shortestPath(int n, int m, vector<vector<int>>& edges) {
        // Build adjacency list
        auto adj = buildAdjList(n, edges);
        
        // Initialize distances and parents
        vector<int> dist(n + 1, INT_MAX);
        vector<int> parent(n + 1, -1);
        dist[1] = 0;
        
        // Min-heap: (distance, node)
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        pq.emplace(0, 1);
        
        // Dijkstra's algorithm
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            
            if (d > dist[u]) continue; // Skip if we found a better path already
            
            for (auto [v, w] : adj[u]) {
                if (dist[v] > dist[u] + w) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.emplace(dist[v], v);
                }
            }
        }
        
        // Check if path exists
        if (dist[n] == INT_MAX) {
            return {-1};
        }
        
        // Reconstruct path
        vector<int> path;
        for (int v = n; v != -1; v = parent[v]) {
            path.push_back(v);
        }
        reverse(path.begin(), path.end());
        
        // Prepend total weight
        path.insert(path.begin(), dist[n]);
        
        return path;
    }
};
