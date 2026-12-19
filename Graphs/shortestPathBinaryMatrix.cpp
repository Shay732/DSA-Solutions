#include<queue>
#include<vector>
using namespace std;

//Leetcode: 1091. Shortest Path in a Binary Matrix

class SolutionDFS {         //horrible exponential complexity, TLE
public:
//updates shortest[r][c] to store the shortest dist to that cell
    void sp(int r, int c, int dist, vector<vector<int>>& grid, vector<vector<int>>& shortest, const vector<vector<int>>& dirs){
        int n = grid.size();
        if(r >= n || c >= n || c < 0 || r < 0 || grid[r][c] != 0){
            return;
        }
        if(shortest[r][c] <= dist) return;
        shortest[r][c] = dist;

        if(r == n - 1 && c == n - 1) return ;

        for(const auto& dir: dirs){
            int row = r + dir[0];
            int col = c + dir[1];
            sp(row, col, dist + 1, grid, shortest, dirs);
        }
    }
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        
        if(grid[0][0] != 0 || grid[n-1][n-1] != 0) return -1;

        vector<vector<int>> dirs = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
        vector<vector<int>> shortest(n, vector<int>(n, 1e7));
        sp(0, 0, 1, grid, shortest, dirs);
    
        return shortest[n-1][n-1] >= 1e7? -1: shortest[n-1][n-1];
    }
};

class SolutionBFS{         //BFS O(n^2), O(n^2)
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();

        if(grid[0][0] != 0 || grid[n-1][n-1] != 0) return -1;

        queue<pair<int, int>> q;      //{r, c}
        q.push({0, 0});

        vector<vector<bool>> visited(n, vector<bool>(n, false));
        visited[0][0] = true;

        vector<vector<int>> dirs = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
        
        int dist = 1;

        while(!q.empty()){
            int levelSize = q.size();
            for(int i = 0; i < levelSize; ++i){
                int r = q.front().first;
                int c = q.front().second;
                q.pop();
                
                if(r == n-1 && c == n-1){
                    return dist;
                }
                
                for(const auto& dir: dirs){
                    int nr = r + dir[0];
                    int nc = c + dir[1];
                    if(nr >= 0 && nr < n && nc < n && nc >=0 && grid[nr][nc] == 0 && !visited[nr][nc]){
                        visited[nr][nc] = true;
                        q.push({nr, nc});
                    }
                }
            }
            dist++;
        }
        return -1;
    }
};

class Solution { // BFS O(n^2), O(n) use the grid itself instead of visited
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();

        if (grid[0][0] != 0 || grid[n - 1][n - 1] != 0)
            return -1;

        queue<pair<int, int>> q; //{r, c}
        q.push({0, 0});

        //vector<vector<bool>> visited(n, vector<bool>(n, false));
        grid[0][0] = 1;

        vector<vector<int>> dirs = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1},
                                    {0, 1},   {1, -1}, {1, 0},  {1, 1}};

        int dist = 1;

        while (!q.empty()) {
            int levelSize = q.size();
            for (int i = 0; i < levelSize; ++i) {
                int r = q.front().first;
                int c = q.front().second;
                q.pop();

                if (r == n - 1 && c == n - 1) {
                    return dist;
                }

                for (const auto& dir : dirs) {
                    int nr = r + dir[0];
                    int nc = c + dir[1];
                    if (nr >= 0 && nr < n && nc < n && nc >= 0 &&
                        grid[nr][nc] == 0) {
                        grid[nr][nc] = true;
                        q.push({nr, nc});
                    }
                }
            }
            dist++;
        }
        return -1;
    }
};


