#include <iostream>
#include <vector>
#define INF 1e8

using namespace std;

void printPath(int v, vector<int>parent){
  if(parent[v] == -1){
    cout << v;
    return ;
  }

  printPath(parent[v], parent);

  cout << " -> " << v;
}

void bellFord(int V, int E, int src, vector<vector<int>>& edges){
  vector<vector<int>> dp(V, vector<int>(V, INF));
  vector<int> parent(V, -1);

  //base condition
  dp[0][src] = 0;

  for(int i = 1 ; i < V ; i++){
    dp[i] = dp[i-1];

    for(int j = 0 ; j < E ; j++){
      int u = edges[j][0];
      int v = edges[j][1];
      int wt = edges[j][2];

      if(dp[i - 1][u] != INF && dp[i-1][u] + wt < dp[i][v]){
        dp[i][v] = dp[i-1][u] + wt;
        parent[v] = u;
      }
    }
  }

  //check for the negative cycle
  for(int j = 0 ; j < E ; j++){
    int u = edges[j][0];
    int v = edges[j][1];
    int wt = edges[j][2];

    if(dp[V - 1][u] != INF && dp[V-1][u] + wt < dp[V-1][v]){
      cout << "Negative Cycle Detected.\n";
      return;
    }
  }

  cout << "\nShortest distance from Source "<< src << " :"<< endl;
  //print the shortest distance
  for(int i = 0; i< V; i++){
    if(dp[V-1][i] == INF){
      cout << "Vertex " << i << " : NO PATH" << endl;
    } else {
      cout << "Vertex " << i << " : " << dp[V-1][i] << endl;
    }
  }

  //print the paths
  cout << "\nPaths:)" << endl;
  for(int i = 0; i< V; i++){
    cout << "Path to " << i << " : ";
    printPath(i, parent);
    cout << endl;
  }
}

int main(){
  int V, E, src;
  cout << "Enter the No of Vertices and Edges:\n";
  cin >> V >> E;

  cout << "Enter the source Node: \n";
  cin >> src;

  vector<vector<int>> Edges(E, vector<int>(3));
  cout << "Enter the edges (u v wt): \n";
  for(int i = 0 ; i < E; i++){
    cin >> Edges[i][0] >> Edges[i][1] >> Edges[i][2];
  }

  bellFord(V, E, src, Edges);

  cout << "This was Bellman Ford Algorithm.\n";

  return 0;
}