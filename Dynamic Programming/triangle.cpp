#include<algorithm>
#include<vector>
using namespace std;

//Leetcode 120. Triangle

//Recursion
//O(2^n), O(n)
int minSum(vector<vector<int>>& triangle, int row, int col){
    if(row == triangle.size() - 1){
        return triangle[row][col];
    }
    return triangle[row][col] + min(minSum(triangle, row+1, col), minSum(triangle, row+1, col+1));
}
int minimumTotal(vector<vector<int>>& triangle) {
    return minSum(triangle, 0, 0);
}

//Memoization
//O(n^2), O(n^2)
int ms(vector<vector<int>>& triangle, int row, int col, vector<vector<int>>& dp){
    if(row == triangle.size() - 1){
        return triangle[row][col];
    }

    if(dp[row][col] != 1e9){
        return dp[row][col];
    }

    return dp[row][col] = triangle[row][col] + min(ms(triangle, row+1, col, dp), ms(triangle, row+1, col+1, dp));
}
int minTotal(vector<vector<int>>& triangle){
    int n = triangle.size();
    vector<vector<int>> dp(n, vector<int>(n, 1e9));
    return(ms(triangle, 0, 0, dp));
}

//Tabulation
//O(n^2), O(n)
int MinimumTotal(vector<vector<int>>& triangle){
    int n = triangle.size();
    vector<int> last(n, 1e9);
    last[0] = triangle[0][0];
    vector<int> curr = last;
    for(int i = 1; i < n; ++i){
        for(int j = 0; j < i+1; ++j){
            int b = 1e9;
            if(j != 0){
                b = last[j-1]; 
            }
            curr[j] = triangle[i][j] + min(last[j], b);
        }
        last = curr;
    }
    return *min_element(curr.begin(), curr.end());
}
int MT(vector<vector<int>>& triangle){
    int n = triangle.size();
    vector<int> dp = triangle[n-1];

    for(int i = n-2; i >= 0; --i){
        for(int j = 0; j <= i; ++j){
            dp[j] = triangle[i][j] + min(dp[j], dp[j+1]);
        }
    }
    return dp[0];
}