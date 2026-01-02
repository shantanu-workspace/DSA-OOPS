#include<iostream>
#include<queue>
#include<vector>
using namespace std;

int count(int r, int c){
    if(r == 1 || c == 1){
        return 1;
    }

    int left = count(r - 1, c);
    int right = count(r, c - 1);

    return left + right;    
}

void paths(string p , int r, int c){
    if(r == 1 && c == 1){
        cout << p << endl;
        return;
    }

    if(r > 1){
        paths(p + 'D', r - 1, c);
    }

    if(c > 1){
        paths(p + 'R', r , c - 1);
    }
}

void pathsRestrictions(string p , vector<vector<bool>>& maze, int r , int c){
    int rows = maze.size();
    int col = maze[0].size();

    if(r == rows - 1 && c == col - 1){
        cout << p << endl;
        return;
    }

    if(maze[r][c] == false){
        return;
    }

    maze[r][c] = false;

    if(r < rows - 1){
        pathsRestrictions(p + 'D', maze ,r + 1, c);
    }

    if(c < col - 1){
        pathsRestrictions(p + 'R', maze , r , c + 1);
    }

    if(r > 0){
        pathsRestrictions(p + 'U', maze , r - 1, c);
    }

    if(c > 0){
        pathsRestrictions(p + 'L', maze , r , c - 1);
    }

    maze[r][c] = true;

}

void pathsRestrictionsWArray(string p , vector<vector<bool>>& maze, int r , int c, vector<vector<int>>& arrPath, int steps){
    int rows = maze.size();
    int col = maze[0].size();

    if(r == rows - 1 && c == col - 1){
        arrPath[r][c] = steps;

        // Print the path in grid format
        for(auto& row : arrPath){
            for(auto val : row){
                cout << val << " ";
            }
            cout << endl;
        }

        cout << p << endl << endl;
        return;
    }

    if(maze[r][c] == false){
        return;
    }

    maze[r][c] = false;
    arrPath[r][c] = steps;

    if(r < rows - 1){
        pathsRestrictionsWArray(p + 'D', maze , r + 1, c, arrPath, steps + 1);
    }

    if(c < col - 1){
        pathsRestrictionsWArray(p + 'R', maze , r , c + 1, arrPath, steps + 1);
    }

    if(r > 0){
        pathsRestrictionsWArray(p + 'U', maze , r - 1, c, arrPath, steps + 1);
    }

    if(c > 0){
        pathsRestrictionsWArray(p + 'L', maze , r , c - 1, arrPath, steps + 1);
    }

    // Backtrack
    maze[r][c] = true;
    arrPath[r][c] = 0;
}




int main(){

    int noOfPaths = count(6,6);
    cout << noOfPaths << endl;
    paths("", 6,6);

    // vector<vector<bool>> maze = {
    //     {true, true, true},
    //     {true, true, true},
    //     {true, true, true}
    // };

    // // pathsRestrictions("", maze, 0, 0);

    // vector<vector<int>> path(3, vector<int>(3, 0));

    // pathsRestrictionsWArray("", maze, 0, 0, path, 1);
    return 0;
}