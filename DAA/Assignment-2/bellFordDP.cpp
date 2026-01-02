#include <iostream>
#include <vector>
#define INF 1e8
using namespace std;

void printPath(int v, vector<int>& parent){
    if(parent[v] == -1){
        cout << v;
        return;
    }
    printPath(parent[v], parent);
    cout << " -> " << v;
}

void bellmanFord(int V, int E, int src, vector<vector<int>>& edges){
    vector<vector<int>> dp(V, vector<int>(V, INF));
    vector<int> parent(V, -1);

    dp[0][src] = 0; // base case

    for(int i = 1; i < V; i++){
        dp[i] = dp[i-1]; // copy previous row
        for(int j = 0; j < E; j++){
            int u = edges[j][0];
            int v = edges[j][1];
            int wt = edges[j][2];

            if(dp[i-1][u] != INF && dp[i-1][u] + wt < dp[i][v]){
                dp[i][v] = dp[i-1][u] + wt;
                parent[v] = u;
            }
        }
    }

    // Negative cycle check
    for(int j = 0; j < E; j++){
        int u = edges[j][0], v = edges[j][1], wt = edges[j][2];
        if(dp[V-1][u] != INF && dp[V-1][u] + wt < dp[V-1][v]){
            cout << "\nNegative Cycle Detected\n";
            return;
        }
    }

    cout << "\nShortest Distances from Source " << src << ":\n";
    for(int i = 0; i < V; i++){
        if(dp[V-1][i] == INF)
            cout << "Vertex " << i << " : No Path\n";
        else
            cout << "Vertex " << i << " : " << dp[V-1][i] << "\n";
    }

    cout << "\nPaths:\n";
    for(int i = 0; i < V; i++){
        if(dp[V-1][i] == INF) continue;
        cout << "Path to " << i << ": ";
        printPath(i, parent);
        cout << endl;
    }
}

int main(){
    int V, E, src;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    cout << "Enter source vertex: ";
    cin >> src;

    vector<vector<int>> edges(E, vector<int>(3));
    cout << "Enter edges (u v weight):\n";
    for(int i = 0; i < E; i++){
        cin >> edges[i][0] >> edges[i][1] >> edges[i][2];
    }

    bellmanFord(V, E, src, edges);
    return 0;
}
