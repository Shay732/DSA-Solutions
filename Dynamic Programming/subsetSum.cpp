#include<vector>
using namespace std;

//Subset Sum equal to target

//O(target * n), O(target * n)
bool iss(vector<int>& arr, int target, int i, vector<vector<int>>& memo){ //return true if a subset made using arr[i] to arr.back() sums to target
    if(i == arr.size()){
        return 0 == target;
    }

    if(memo[target][i] != -1) return memo[target][i];

    //add the current element or not
    bool add = false;
    if(arr[i] <= target){
        add = iss(arr, target - arr[i], i + 1, memo);
    }

    bool dontAdd = iss(arr, target, i + 1, memo);
    
    return memo[target][i] = add || dontAdd;
}
bool IsSubsetSum(vector<int>& arr, int target){
    vector<vector<int>> memo(5002, vector<int>(101, -1));
    return iss(arr, target, 0, memo);
}

//Tabulation
//O(n*target), O(target)
bool isSubsetSum(vector<int>& arr, int target){
    vector<int> dp(target + 1, 0);
    dp[0] = true;

    for(int num: arr){
        for(int t = target; t >= num; t--){
            dp[t] = dp[t] || dp[t - num];
        }
    }
    return dp[target];
}