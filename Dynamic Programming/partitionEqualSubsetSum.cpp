#include<algorithm>
#include<vector>
using namespace std;

void cP(vector<int>& nums, int a, int b, int i, bool& cp){
    if(i == nums.size()){
        if(a == b) cp = true;
        return;
    }

    //either add to a or b
    cP(nums, a+nums[i], b, i+1, cp);
    cP(nums, a, b+nums[i], i+1, cp);
}
bool CanPartition(vector<int>& nums) {
    bool cp = false;
    cP(nums, 0, 0, 0, cp);
    return cp;
}


bool cp(vector<int>& nums, int i, int a, int b){      //returns true if can be split equally from index i to the end
    if(i == nums.size()){
        return a == b;
    }

    bool add2a = cp(nums, i+1, a+nums[i], b);
    bool add2b = cp(nums, i+1, a, b+nums[i]);

    return add2a || add2b;
}
bool can_partition(vector<int>& nums){
    return cp(nums, 0, 0, 0);
}

//Memoized solution
//O(n*target), O(n*target)
bool c_p(vector<int>& nums, int i, int target, vector<vector<int>>& memo){
    if(target == 0) return true;
    if(target < 0 || i == nums.size()){
        return false;
    }

    if(memo[i][target] != -1) return memo[i][target];

    bool include = c_p(nums, i+1, target-nums[i], memo);
    bool notInclude = c_p(nums, i+1, target, memo);

    return memo[i][target] = include || notInclude;
}
bool can_Partition(vector<int>& nums){
    int total = 0;
    for(int num: nums){
        total += num;
    }
    if(total % 2 != 0) return false;       //total sum has to be even

    //if we can find a sum == total/2, return true
    //we can either include an element or not
    int target = total/2;
    int n = nums.size();
    vector<vector<int>> memo(n, vector<int>(target+1, -1));       //memo[i][target]
    return c_p(nums, 0, target, memo);
}

// Tabulation
// O(n*target), O(target)
bool canPartition(vector<int>& nums) {
    int total = 0;
    for (int num : nums) {
        total += num;
    }

    if (total % 2 != 0)
        return false;
    int target = total / 2;

    int n = nums.size();
    vector<bool> dp(target + 1,
                    false); // dp[a] is true if i can make a sum of a
    dp[0] = true;
    for (int i = 0; i < n; ++i) {
        for (int j = target; j >= nums[i]; --j) {
            if (dp[j - nums[i]] == true) {
                dp[j] = true;
            }
        }
    }

    return dp[target];
}