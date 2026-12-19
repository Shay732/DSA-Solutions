#include<vector>
#include<iostream>
#include<climits>
using namespace std;

//Leetcode 1463. Cherry Pickup II

//returns max cherries if robots 1, 2 start from r, c1; r, c2 with an accumulated number of cherries(currSum)
void cp(vector<vector<int>>& grid, int r, int c1, int c2, int currSum, int& maxSum){    
    int rows = grid.size();
    int cols = grid[0].size();

    if(c1<0 || c1 >= cols || c2 < 0 || c2 >= cols){
        return;
    }

    currSum += grid[r][c2];
    if(c1 != c2) currSum += grid[r][c1];

    if(r == rows-1){
        maxSum = max(currSum, maxSum);
        return;
    }

    for(int i = -1; i <= 1; ++i){
        for(int j = -1; j <=1; ++j){
            cp(grid, r+1, c1+i, c2+j, currSum, maxSum);
        }
    }

}
int cherrypickup(vector<vector<int>>& grid){
    int maxSum = -1e9;
    cp(grid, 0, 0, grid[0].size()-1, 0, maxSum);
    return maxSum;
}

//Memoization
//Return max cherries if robots start from r, c1, c2
int dp(vector<vector<int>>& grid, int r, int c1, int c2, vector<vector<vector<int>>>& memo){    
    int rows = grid.size();
    int cols = grid[0].size();

    if(c1<0 || c1 >= cols || c2 < 0 || c2 >= cols){
        return 0;   //or return a negative number eg -1e9
    }

    if(memo[r][c1][c2] != -1) return memo[r][c1][c2];

    int cherries = grid[r][c2];
    if(c1 != c2) cherries += grid[r][c1];

    if(r == rows-1){
        return memo[r][c1][c2] = cherries;
    }

    int maxSum = -1e9;
    for(int i = -1; i <= 1; ++i){
        for(int j = -1; j <=1; ++j){
            maxSum = max(maxSum, dp(grid, r+1, c1+i, c2+j, memo));
        }
    }
    return memo[r][c1][c2] = maxSum + cherries;
}
int cherry_Pickup(vector<vector<int>>& grid){
    vector<vector<vector<int>>> memo(75, vector<vector<int>>(75, vector<int>(75, -1)));
    return dp(grid, 0, 0, grid[0].size()-1, memo);
}

//Tabulation
//table will have all possible current sum at a given column in the form of a vector
int cherryPickup(vector<vector<int>>& grid){
    int rows = grid.size();
    int cols = grid[0].size();
    vector<vector<int>> table(cols);
    for(int i = 0; i < cols; ++i){
        table[i].push_back(grid[rows-1][i]);
    }

    for(int row = rows-2; row >= 0; --row){
        for(int col = 0; col < cols; ++col){

        } 
    }
}

int main(){
    vector<vector<int>> vec = {
    {3, 1, 1},
    {2, 5, 1},
    {1, 5, 5},
    {2, 1, 1}
    };
    cout<<cherryPickup(vec);
    return 0;
}