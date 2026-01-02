#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int uniquePathsWithObstacles(vector<vector<int>> &obstacleGrid)
{
    int m = obstacleGrid.size();
    int n = obstacleGrid[0].size();

    // vector<vector<int>>dp(m , vector<int>(n , -1));  //memoization O(m x n) O(m x n)

    if (obstacleGrid[m - 1][n - 1] == 1)
        return 0;

    // return solve(0, 0, m, n, obstacleGrid, dp);

    vector<vector<int>> dp(m, vector<int>(n, 1)); // tabulation

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (obstacleGrid[i][j] == 1)
            {
                dp[i][j] = 0; // 0 for a stone
            }
        }
    }

    for (int i = 1; i < m; i++)
    {
        for (int j = 1; j < n; j++)
        {
            if (dp[i][j] != 0)
            {
                // if there's a stone then skip
                    dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
            }
        }
    }

    return dp[m - 1][n - 1];
}

int main()
{
    vector<vector<int>> oS = {{0, 0, 0}, {0, 0, 0}, {0, 0, 1}};

    int nP = uniquePathsWithObstacles(oS);

    cout << nP << endl ;

    return 0;
}