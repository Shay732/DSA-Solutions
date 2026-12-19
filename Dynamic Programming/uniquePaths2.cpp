#include<iostream>
#include<vector>
using namespace std;

//Leetcode 63. Unique Paths II

//Recursion
//O(2^(m+n)), O(n+m)
int upwo(vector<vector<int>>& obstacleGrid, int m, int n, const int a, const int b){
    if(obstacleGrid[m][n] == 1) return 0;
    if(m == 0){
        if(n < b) return 1;
        return 0;
    }
    if(n == 0){
        if(m < a) return 1;
        return 0;
    }
    return upwo(obstacleGrid, m-1, n, a, b) + upwo(obstacleGrid, m, n-1, a , b);
}
int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
    int m = obstacleGrid.size(); int n = obstacleGrid[0].size();
    int a = m, b = n;
    for(int i = 0; i < n; ++i){
        if(obstacleGrid[0][i] == 1) {
            b = i;
            break;
        }
    }
    for(int i = 0; i < m; ++i){
        if(obstacleGrid[i][0] == 1) {
            a = i;
            break;
        }
    }
    return upwo(obstacleGrid, m-1, n-1, a, b);
}

//Memoization
//O(n*m), O(n*m)
int Upwo(vector<vector<int>>& obstacleGrid, int m, int n, const int a, const int b, vector<vector<int>>& dp){
    if(obstacleGrid[m][n] == 1) return 0;
    if(m == 0){
        if(n < b) return 1;
        return 0;
    }
    if(n == 0){
        if(m < a) return 1;
        return 0;
    }

    if(dp[m][n] != -1) return dp[m][n];
    return dp[m][n] = Upwo(obstacleGrid, m-1, n, a, b, dp) + Upwo(obstacleGrid, m, n-1, a , b, dp);
}
int UniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
    int m = obstacleGrid.size(); int n = obstacleGrid[0].size();
    int a = m, b = n;
    for(int i = 0; i < n; ++i){
        if(obstacleGrid[0][i] == 1) {
            b = i;
            break;
        }
    }
    for(int i = 0; i < m; ++i){
        if(obstacleGrid[i][0] == 1) {
            a = i;
            break;
        }
    }
    vector<vector<int>> dp(m, vector<int>(n, -1));
    return Upwo(obstacleGrid, m-1, n-1, a, b, dp);
}

//Tabulation
//O(n*m), O(n)
int unique_paths_with_obstacles(vector<vector<int>>& obstacleGrid){
    int m = obstacleGrid.size();
    int n = obstacleGrid[0].size();
    vector<int> dp(n, 0);
    for(int i = 0; i < n; ++i){     //possible no of paths for ith column in first row is one before obstacle
        if(obstacleGrid[0][i] == 1){
            break;
        }
        dp[i] = 1;
    }
    for(int i = 1; i < m; ++i){
        for(int j = 0; j < n; ++j){
            if(obstacleGrid[i][j] == 1) {
                dp[j] = 0;
            }
            else{
                if(j != 0){
                    dp[j] = dp[j] + dp[j-1];
                }
            }
        }
    }
    return dp.back();
}


int main(){
    vector<vector<int>> v = {
    {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0},
    {1,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0},
    {1,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,1},
    {0,0}, {0,0}, {1,0}, {0,0}, {0,0}, {0,1},
    {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0},
    {0,0}, {0,1}, {0,0}, {0,0}, {0,0}, {0,0},
    {1,0}, {0,0}, {0,0}, {0,0}, {0,0}
    };
    cout<<unique_paths_with_obstacles(v);
    return 0;
}