#include<queue>
#include<vector>
using namespace std;

//Leetcode 200. Number of Islands

class SolnUsingVisited{
private:
    //O(m*n), O(m*n) worst case
    void traverse(const vector<vector<char>>& grid, vector<vector<bool>>& visited, int r, int c){
        int m = grid.size();
        int n = grid[0].size();
        if(r < 0 || c < 0 || r >= m || c >= n || grid[r][c] == '0' || visited[r][c]){
            return;
        }

        visited[r][c] = true;
        traverse(grid, visited, r + 1, c);
        traverse(grid, visited, r - 1, c);
        traverse(grid, visited, r, c - 1);
        traverse(grid, visited, r, c + 1);
    }

public:
    //O(m*n), O(m*n)
    int numIslands(vector<vector<char>>& grid) {
    int m = grid.size();
    int n = grid[0].size();
    int count = 0;
    vector<vector<bool>> visited(m, vector<bool>(n, false));
    
    for(int r = 0; r < m; ++r){
        for(int c = 0; c < n; ++c){
            if(!visited[r][c] && grid[r][c] == '1'){
                traverse(grid, visited, r, c);
                count++;
            }
        }
    }

    return count;
    }
};

class Solution{
    void traverse(vector<vector<char>>& grid, int r, int c){
        int m = grid.size();
        int n = grid[0].size();
        if(r < 0 || c < 0 || r >= m || c >= n || grid[r][c] == '0'){
            return;
        }

        grid[r][c] = '0';   //effectively sink the visited islands
        traverse(grid, r + 1, c);
        traverse(grid, r - 1, c);
        traverse(grid, r, c - 1);
        traverse(grid, r, c + 1);
    }
public:
    //O(m*n), O(m*n)    even though no visited matrix, recursion stack can still go n*m deep worst case
    int numIslands(vector<vector<char>>& grid) {
    int m = grid.size();
    int n = grid[0].size();
    int count = 0;
    
    for(int r = 0; r < m; ++r){
        for(int c = 0; c < n; ++c){
            if(grid[r][c] == '1'){
                traverse(grid, r, c);
                count++;
            }
        }
    }

    return count;
    }
};

class SolutionBFS{
public:
//O(n*m), O(min(n, m))
    int numIslands(vector<vector<char>>& grid){
        int m = grid.size();
        int n = grid[0].size();
        int count = 0;

        int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

        for(int row = 0; row < m; ++row){
            for(int col = 0; col < n; ++col){
                if(grid[row][col] == '1'){
                    queue<pair<int, int>> q;
                    q.push({row, col});
                    grid[row][col] = '0';
                    count++;

                    //traverse
                    while(!q.empty()){
                        int r = q.front().first;
                        int c = q.front().second;
                        q.pop();

                        for(auto dir: dirs){
                            int new_r = r + dir[0];
                            int new_c = c + dir[1];
                            if(new_r >= 0 && new_c >=0 && new_r < m && new_c < n && grid[new_r][new_c] == '1'){
                                q.push({new_r, new_c});
                                grid[new_r][new_c] = '0';
                            }
                        }
                    }
                }
            }
        }
        return count;
    }
};