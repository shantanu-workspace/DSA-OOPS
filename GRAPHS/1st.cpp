#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// BFS traversal of the graph
vector<int> bfsTraversal(int n, vector<int> adj[])
{
    // will be using a 0 indexed graph
    int vis[n] = {0};
    vis[0] = 1;

    queue<int> q;
    q.push(0);
    vector<int> bfs;

    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        bfs.push_back(node);

        for (auto it : adj[node])
        {
            if (!vis[it])
            {
                vis[it] = 1;
                q.push(it);
            }
        }
    }

    return bfs;

    // SC : O(N + N + N) = O(N) (queue, bfs vector, vis vector)
    // TC : O(N) + O(2E)  (while loop + for loop)
};

int main()
{

    // int n , m;
    // cin >> n >> m;   // n for nodes , m for edges

    // //making the graph here;

    // //using adjacency matrix : space (O(n x n))
    // int adj[n+1][n+1];
    // for(int i = 0 ; i< m; i++){
    //     int u, v;        //so u , v means theres an edge between u and v + v and u
    //     cin >> u >> v;   
    //     adj[u][v] = 1;
    //     adj[v][u] = 1;
    // }


// Adjacency list : space(O(2 * Edges))     --> for undirected Graphs
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1); // Changed to vector of vectors

    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);      // --> for directed graphs this line wont be used and the space req : O(Edges)
    }

    return 0;
}


// BFS   DFS


