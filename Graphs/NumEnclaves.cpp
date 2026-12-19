#include<vector>
using namespace std;

//Leetcode 1020. Number of Enclaves

//returns number of land cells in an enclave, -1 if the island is at boundary of cell
int traverse(vector<vector<int>>& grid, int r, int c){
    int m = grid.size();
    int n = grid[0].size();
    if(r < 0 || c < 0 || r >= m || c >= n){ //walked out, count none
        return -1;
    }
    if(grid[r][c] == 0){
        return 0;
    }

    grid[r][c] = 0;   //effectively sink the visited islands
    int a = traverse(grid, r + 1, c);
    int b = traverse(grid, r - 1, c);
    int cc = traverse(grid, r, c - 1);
    int d = traverse(grid, r, c + 1);
    if(a == -1 || b == -1 || cc == -1 || d == -1){
        return -1;  //if a connected land is at boundary, we are not on an enclave
    }
    return 1 + a + b + cc + d;
}

//O(m*n), O(m*n)
int numEnclaves(vector<vector<int>>& grid) {
    int m = grid.size();
    int n = grid[0].size();
    int totalLand = 0;
    for(int row = 0; row < m; ++row){
        for(int col = 0; col < n; ++col){
            if(grid[row][col] == 1){
                int land = traverse(grid, row, col);
                if(land!=-1) totalLand += land;
            }
        }
    }
    return totalLand;
}

class BoundarySinkSolution{
    void sink(vector<vector<int>>& grid, int r, int c){
        int m = grid.size();
        int n = grid[0].size();
        if(r < 0 || c < 0 || r >= m || c >= n || grid[r][c] == 0){
            return;
        }

        grid[r][c] = 0;
        sink(grid, r+1, c);
        sink(grid, r-1, c);
        sink(grid, r, c-1);
        sink(grid, r, c+1);
    }

public:

    int numEnclaves(vector<vector<int>>& grid){
        int m = grid.size();
        int n = grid[0].size();
    
        for(int row = 0; row < m; ++row){
            if(grid[row][0] == 1) sink(grid, row, 0);
            if(grid[row][n-1] == 1) sink(grid, row, n-1);
        }

        for(int col = 0; col < n; ++col){
            if(grid[0][col] == 1) sink(grid, 0, col);
            if(grid[m-1][col] == 1) sink(grid, m-1, col);
        }

        int enclaveLand = 0;
        for(int r = 1; r < m - 1; ++r){
            for(int c = 1; c < n-1; ++c){
                if(grid[r][c] == 1){
                    enclaveLand++;
                }
            }
        }
        return enclaveLand;
    }
};