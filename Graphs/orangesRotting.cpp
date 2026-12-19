#include<algorithm>
#include<climits>
#include<queue>
#include<vector>
using namespace std;

//Leetcode 994. Rotting Orages

//BFS starting from rotten oranges

int orangesRotting(vector<vector<int>>& grid){
    int m = grid.size();
    int n = grid[0].size();
    int fresh = 0;
    int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    queue<pair<int, int>> q;

    for(int r = 0; r < m; ++r){
        for(int c = 0; c < n; ++c){
            if(grid[r][c] == 2){
                q.push({r, c});
            }
            else if(grid[r][c] == 1) fresh++;
        }
    }

    int levels = 0;
    while(!q.empty()){
        int levelSize = q.size();
        for(int i = 0; i < levelSize; ++i){
            int row = q.front().first;
            int col = q.front().second;
            q.pop();

            for(auto dir: dirs){
                int newr = row + dir[0];
                int newc = col + dir[1];
                bool inBounds = newr >= 0 && newr < m && newc >= 0 && newc < n;
                if(inBounds && grid[newr][newc] == 1){
                    q.push({newr, newc});
                    grid[newr][newc] = 2;
                    fresh--;
                }
            }
        }
        if(!q.empty()) levels++;    //or add a fresh condition to the while loop
    }

    return fresh == 0? levels: -1;
}