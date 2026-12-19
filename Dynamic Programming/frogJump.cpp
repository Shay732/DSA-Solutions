#include<climits>
#include<vector>
#include<cmath>
using namespace std;

//O(2^n), O(n)
int fJ(vector<int>& heights, int i){    //min energy required to go the that step
    if(i == 0){
        return 0;
    }

    int d1 = abs(heights[i] - heights[i-1]) + fJ(heights, i-1);
    int d2 = i>1? abs(heights[i] - heights[i-2]) + fJ(heights, i-2): INT_MAX;
    return min(d1, d2);
}
int FrogJump(vector<int>& heights) {
    return fJ(heights, heights.size()-1);
}

//Memo
//O(n), O(n)
int dp(vector<int>& heights, int i, vector<int>& memo){
    if(i == 0){
        return 0;
    }

    if(memo[i] != -1){
        return memo[i];
    }

    int d1 = abs(heights[i] - heights[i-1]) + dp(heights, i-1, memo);
    int d2 = i>1? abs(heights[i] - heights[i-2]) + dp(heights, i-2, memo): INT_MAX;

    return memo[i] = min(d1, d2);
}
int frog_jump(vector<int>& heights){
    int n = heights.size();
    vector<int> memo(n, -1);
    return(dp(heights, n-1, memo));
}

//Tabulation
//O(n), O(1)
int frogJump(vector<int>& heights){
    int e_2 = 0;        //for i-2 th step
    int e_1 = 0;
    int n = heights.size();
    if(n>1){
        e_1 = abs(heights[0] - heights[1]);       //min energy required to get to i-1 th step
    }
    for(int i = 2; i < n; ++i){
        int temp = e_1;
        e_1 = min(e_1 + abs(heights[i-1] - heights[i]), e_2 + abs(heights[i] - heights[i-2]));
        e_2 = temp;
    }
    return e_1;
}