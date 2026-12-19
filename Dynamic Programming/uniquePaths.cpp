#include<iostream>
#include<vector>
using namespace std;

//Leetcode 62. Unique Paths

//Recursion 
//O(2^(n+m)), O(m+n)
int uniquePaths(int m, int n) {
    if(m == 1 || n == 1) return 1;
    return uniquePaths(m-1, n) + uniquePaths(m, n-1);
}

//DP
//Tabulation
//O(n*m), O(n+m)
int UniquePaths(int m, int n){
    if(m == 1 || n == 1) return 1;
    vector<vector<int>> paths(m, vector<int> (n, -1));      //dp[a][b] gives no of unique paths for axb
    paths[0] = vector<int>(n, 1);
    for(int i = 1; i < m; ++i) paths[i][0] = 1;

    for(int i = 1; i < m; ++i){
        for(int j = 1; j < n; ++j){
            paths[i][j] = paths[i - 1][j] + paths[i][j - 1];
        }
    }

    return paths[m-1][n-1];
}

//space can be optimized to O(n) if we keep only one row for each i, we don't need any other rows as we are only concerned with UP and LEFT
int UP(int m, int n){
    vector<int> rowPaths(n, 1);     //Going to any cell on the first row has one possible path
    for(int i = 1; i < m; ++i){
        for(int j = 1; j < n; ++j){
            rowPaths[j] = rowPaths[j-1] + rowPaths[j];  //rowpaths[j] is the UP, rowpaths[j-1] is the LEFT we just calcualted in the last iteration
        }
    }
    return rowPaths.back();
}

//Memoization
int unique_paths(int m, int n, vector<vector<int>>& paths){
    if(m == 0 || n == 0){
        return 1;
    }

    if(paths[m][n] != -1) return paths[m][n];
    return paths[m][n] = unique_paths(m-1, n, paths) + unique_paths(m, n-1, paths);
}
int Unique_Paths(int m, int n){
    vector<vector<int>> paths(m, vector<int>(n, -1));
    return unique_paths(m-1, n-1, paths);
}

int main(){
    cout<<uniquePaths(3, 2);
    return 0;
}
