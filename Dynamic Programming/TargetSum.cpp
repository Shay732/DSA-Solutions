#include<numeric>
#include<vector>
#include<algorithm>
using namespace std;

//Leetcode 494. Target Sum

//O(2^n), O(n)
void FT(vector<int>& nums, const int target, int i, int currSum, int& count){
    if(i == nums.size()){
        if(currSum == target) count++;
        return;
    }

    //add
    FT(nums, target, i+1, currSum+nums[i], count);
    //subtract
    FT(nums, target, i+1, currSum - nums[i], count);
}
int FindTargetSumWays(vector<int>& nums, int target) {
    int count = 0;
    FT(nums, target, 0, 0, count);
    return count;
}

//Subproblems, FT returns the number of ways nums elements starting from a to n-1 can be added(or subtracted) to 
//get target
//then if we add a-1 th element, we need the number of ways we can
//get t = (target - nums[a-1]) as t + nums[a-1] == target 
// if we subtract a-1 th element, we need the no. of ways we can get
//target + nums[a-1]

//Memoized solution
//O(n * sum) both
int ft(vector<int>& nums, int target, int i, vector<vector<int>>& memo){
    if (abs(target) > 1000) return 0;
    
    if(i == nums.size()){
        return 0 == target;
    }

    int memo_target = 1000 + target; //max sum is 1000 for this problem, so add an offset of 1000 to prevent negative index
    if(memo[memo_target][i] != -1) return memo[memo_target][i];

    //add
    int a = ft(nums, target - nums[i], i + 1, memo);
    //subtract
    int s = ft(nums, target + nums[i], i + 1, memo);

    return memo[memo_target][i] = a + s;
}
int findTargetSumWays(vector<int>& nums, int target){
    vector<vector<int>> memo(2001, vector<int>(nums.size() + 1, -1));
    return ft(nums, target, 0, memo);
}

//Tabulation
int find_target_sumWays(vector<int> nums, int target){      //O((n-1)(2S+1)), O((n)(2S+1))  => O(n(S+1)) both   S is the maxSum
    int n = nums.size();
    vector<vector<int>> dp(
        n, vector<int>(2001, 0)); // dp[index][sum] = no of ways to get
                                        // that sum with nums upto that index

    dp[0][1000 + nums[0]] = 1, dp[0][1000 - nums[0]] += 1;
    for (int i = 1; i < n; ++i) {
        for (int sum = 0; sum < dp[i - 1].size(); ++sum) {
            int count = dp[i - 1][sum];
            if(count == 0) continue;
            dp[i][sum + nums[i]] += count;
            dp[i][sum - nums[i]] += count;
        }
    }

    return dp[n - 1][target + 1000];
}


int find_Target_sumWays(vector<int> nums, int target){      //O(n(S+1)), O(S)
    int n = nums.size();
    int S = accumulate(nums.begin(), nums.end(), 0);
    if(abs(target) > S) return 0;
    vector<int> prev(2*S+1, 0), curr(2*S+1, 0);

    prev[S + nums[0]] = 1, prev[S - nums[0]] += 1;
    for (int i = 1; i < n; ++i) {
        fill(curr.begin(), curr.end(), 0);
        for (int sum = 0; sum < 2*S+1; ++sum) {
            int count = prev[sum];
            if(count == 0) continue;
            curr[sum + nums[i]] += count;
            curr[sum - nums[i]] += count;
        }
        swap(prev, curr);
    }

    return prev[target + S];
}