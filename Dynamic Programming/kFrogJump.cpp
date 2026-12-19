#include<climits>
#include<algorithm>
#include<vector>
#include<cmath>
using namespace std;

//Frog Jump with K distances
//O(n*k), O(n)
int dp(vector<int>& heights, int k, int i, vector<int>& memo){  //min energy required to reach ith stair
    if(i == 0){
        return 0;
    }

    if(memo[i] != -1){
        return memo[i];
    }

    int a = INT_MAX;
    for(int j = 1; j <= k; ++j){
        if(i<j) break;
        int curr = dp(heights, k, i-j, memo) + abs(heights[i] - heights[i-j]);
        a = min(a, curr);
    }
    return memo[i] = a;
}
int FrogJump(vector<int>& heights, int k) {
    int n = heights.size();
    vector<int> memo(n, -1);
    return dp(heights, k, n-1, memo);
}

//Tabulation
//O(n*k), O(n)
int frogJumP(vector<int>& heights, int k){
    int n = heights.size();
    vector<int> dp(n);
    dp[0] = 0;      //dp[l] is min energy for (l+1)th step 
    for(int i = 1; i < n; ++i){     //every step
        int a = INT_MAX;
        for(int j = 1; j <= k; ++j){     //check every step k before i
            if(i < j) break;
            int curr = dp[i-j] + abs(heights[i] - heights[i-j]);
            a = min(a, curr);
        }
        dp[i] = a;
    }
    return dp.back();
}

//O(n*k), O(k)
int frogJump(vector<int>& heights, int k){
    
}