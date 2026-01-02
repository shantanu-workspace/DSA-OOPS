class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

        // for row, col, time
        queue<pair<pair<int, int>, int>> q;

        vector<vector<int>> vis(n, vector<int>(m, 0));
        int fresh = 0;
        int tm = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == 2) {
                    vis[i][j] = 2;
                    q.push({{i, j}, 0});
                } else if (grid[i][j] == 1) {
                    fresh++;
                }
            }
        }

        int drow[] = {-1, 0, 1, 0};
        int dcol[] = {0, 1, 0, -1};

        while (!q.empty()) {
            int row = q.front().first.first;
            int col = q.front().first.second;
            int t = q.front().second;
            tm = max(t, tm);
            q.pop();

            for (int i = 0; i < 4; i++) {
                int nrow = row + drow[i];
                int ncol = col + dcol[i];

                if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m &&
                    grid[nrow][ncol] == 1 && vis[nrow][ncol] != 2) {
                    q.push({{nrow, ncol}, t + 1});
                    vis[nrow][ncol] = 2;
                    fresh--;
                }
            }
        }

        return (fresh == 0) ? tm : -1;
    }
};


//WEIGHTED - DIRECTED ACYCLIC GRAPH
class Solution {
private:
    void topoSort(int node, vector<vector<pair<int, int>>>& adjList, vector<int>& vis, stack<int>& st) {
        vis[node] = 1;

        for (auto const& edge : adjList[node]) {
            int neighbor_node = edge.first;
            if (!vis[neighbor_node]) {
                topoSort(neighbor_node, adjList, vis, st);
            }
        }

        st.push(node);
    }

public:
    vector<int> shortestPath(int V, int E, vector<vector<int>>& edges) {
        vector<vector<pair<int, int>>> adjList(V);

        for (int i = 0; i < E; ++i) {
            int u = edges[i][0];
            int v = edges[i][1];
            int wt = edges[i][2];
            adjList[u].push_back({v, wt});
        }

        vector<int> vis(V, 0);
        stack<int> st;

        for (int i = 0; i < V; ++i) {
            if (!vis[i]) {
                topoSort(i, adjList, vis, st);
            }
        }

        vector<int> distArray(V, numeric_limits<int>::max());
        distArray[0] = 0; // Source is 0 as per problem statement

        while (!st.empty()) {
            int node = st.top();
            st.pop();

            if (distArray[node] != numeric_limits<int>::max()) {
                for (auto const& edge : adjList[node]) {
                    int neighbor_v = edge.first;
                    int edge_weight = edge.second;

                    if ((long long)distArray[node] + edge_weight < distArray[neighbor_v]) {
                        distArray[neighbor_v] = distArray[node] + edge_weight;
                    }
                }
            }
        }

        for (int i = 0; i < V; ++i) {
            if (distArray[i] == numeric_limits<int>::max()) {
                distArray[i] = -1;
            }
        }

        return distArray;
    }
    
};
