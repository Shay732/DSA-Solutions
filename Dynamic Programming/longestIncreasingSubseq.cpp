#include<queue>
#include<stack>
#include<iostream>
#include<vector>
using namespace std;

//Leetcode 300. Longest Increasing Subsequence

class SolutionMemo {    //O(n^2), O(n)
private:
    //returns longest subseq starting from i
    int longestFrom(int i, vector<int>& nums, vector<int>& memo){       //O(n), O(n)
        int n = nums.size();
        if(i >= n) return 0;
        if(memo[i] != -1) return memo[i];

        int a = 0;
        for(int j = i + 1; j < n; ++j) {
            if(nums[j] > nums[i]){
                a = max(a, longestFrom(j, nums, memo));
            }
        }
        return memo[i] = a + 1;
    }

public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        if(n <= 1) return n;
        int longest = 1;
        vector<int> memo(n, -1);
        for(int i = 0; i < n; ++i){
            if(longest > n - i + 1) break;
            longest = max(longestFrom(i, nums, memo), longest);
        }
        return longest;
    }
};

class SolutionTab{  //O(n^2), O(n)
public:
    int lengthOfLIS(vector<int>& nums){
        int n = nums.size();
        if(n <= 1) return n;

        vector<int> dp(n, 1);
        int longest = 1;
        for(int i = 0; i < n; ++i){
            for(int j = i + 1; j < n; ++j){
                if(nums[j] > nums[i]){
                    dp[j] = max(dp[j], dp[i] + 1);
                }
            }
            longest = max(longest, dp[i]);
        }
        return longest;
    }
};

class SolutionPatienceSorting{  //O(nlogn), O(n)
public:
    int lengthOfLIS(vector<int>& nums){
        int n = nums.size();
        vector<int> tail;
        for(int num: nums){
            auto it = lower_bound(tail.begin(), tail.end(), num);   //binary search to find num or the first number greater than num in a sorted tail vector
            if(it == tail.end()) tail.push_back(num);
            else *it = num;
        }
        return tail.size();
    }
};

int main(){
    SolutionMemo sol;
    vector<int> nums = {0,1,0,3,2,3};
    vector<int> memo(nums.size(), -1);
}