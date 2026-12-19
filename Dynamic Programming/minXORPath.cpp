#include<iostream>
#include<vector>
#include<algorithm>
#include<climits>
using namespace std;

//returns the minCost starting from a given cell(row, col)
int mCost(vector<vector<int>>& grid, int row, int col, vector<vector<int>>& memo) {
    int m = grid.size();
    int n = grid[0].size();
    
    if(memo[row][col] != -1) return memo[row][col];

    if (row == m - 1 && col == n - 1) {
        return memo[row][col] = grid[row][col];
    }

    // either go down or right
    int down = row < m - 1? grid[row][col] ^ mCost(grid, row + 1, col, memo): INT_MAX;
    int right = col < n - 1? grid[row][col] ^ mCost(grid, row, col + 1, memo): INT_MAX;
    return memo[row][col] = min(down, right);
}
int minCost(vector<vector<int>>& grid) { 
    int m = grid.size();
    int n = grid[0].size();

    vector<vector<int>> memo(m, vector<int>(n, -1));
    return mCost(grid, 0, 0, memo); 
}

int main(){
    int a = 5;
    int b = 7;
    cout<<(a^b);
    return 0;
}