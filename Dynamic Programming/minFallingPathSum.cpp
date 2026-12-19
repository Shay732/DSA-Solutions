#include<climits>
#include<algorithm>
#include<vector>
#include<iostream>
using namespace std;

//Leetcode 931. Minimum Falling Path Sum

//Recursion
int MFPS(vector<vector<int>>& matrix, int row, int col){   //returns the min falling path sum starting form (row, col) 
    int n = matrix.size();
    if(col < 0 || col >= n) return 1e5; //invalid path, max path sum for this problem is 100*100
    if(row == n - 1){
        return matrix[row][col];
    }

    int left = matrix[row][col] + MFPS(matrix, row + 1, col - 1);
    int down = matrix[row][col] + MFPS(matrix, row + 1, col);
    int right = matrix[row][col] + MFPS(matrix, row + 1, col + 1);
    return min({left, down, right});
}
int minFallingPathSum(vector<vector<int>>& matrix) {
    int minFPS = INT_MAX;
    int n = matrix.size();
    for(int i = 0; i < n; ++i){
        int currMFPS = MFPS(matrix, 0, i);
        minFPS = min(minFPS, currMFPS);
    }
    return minFPS;
}

// Memoization
int mFPS(vector<vector<int>>& matrix, int row, int col,
            vector<vector<int>>& dp) { // returns the min falling path sum
                                    // starting form (row, col)
    int n = matrix.size();
    if (col < 0 || col >= n)
        return 100000; // invalid path, max path sum for this problem is
                        // 100*100
    if (row == n - 1) {
        return matrix[row][col];
    }

    if (dp[row][col] != 1e5)
        return dp[row][col];

    int left = mFPS(matrix, row + 1, col - 1, dp);
    if (left < 1e5)
        dp[row + 1][col - 1] = left;

    int down = mFPS(matrix, row + 1, col, dp);
    if (down < 1e5) {
        dp[row + 1][col] = down;
    }

    int right = mFPS(matrix, row + 1, col + 1, dp);
    if (right < 1e5) {
        dp[row + 1][col + 1] = right;
    }

    return matrix[row][col] + min({left, down, right});
}
int MinFallingPathSum(vector<vector<int>>& matrix) {
    int minFPS = INT_MAX;
    int n = matrix.size();
    vector<vector<int>> dp(
        n,
        vector<int>(
            n, 1e5)); // using 1e5 because -1 might be a valid path length
    for (int i = 0; i < n; ++i) {
        int currMFPS = mFPS(matrix, 0, i, dp);
        minFPS = min(minFPS, currMFPS);
    }
    return minFPS;
}

// Tabulation
int minFallingPathSuM(vector<vector<int>>& matrix) {
    int n = matrix.size();
    vector<int> last(n, 0);
    vector<int> curr = last;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int a = 1e9, b = 1e9;
            if (j > 0) {
                b = last[j - 1];
            }
            if (j < n - 1) {
                a = last[j + 1];
            }
            curr[j] = matrix[i][j] + min({a, last[j], b});
        }
        last = curr;
    }
    return *min_element(curr.begin(), curr.end());
}

int main(){
    vector<vector<int>> v = {
    {2, 1, 3},
    {6, 5, 4},
    {7, 8, 9}
    };
    cout<<minFallingPathSum(v);
    return 0;
}