#include<vector>
using namespace std;

//Leetcode 55. Jump Game

//I can reach the last(n-1) index if i can reach
//(n-1-a) such that nums[n-1-a] == a
//if i can reach an index where nums[b] >= n-1-b return true

//O(n), O(n)
bool cj(vector<int>& nums, int n){
    if(n == 1) return true;

    for(int i = n-2; i >= 0; --i){
        if(nums[i] >= n-1-i){
            return cj(nums, i+1);
        }
    }
    return false;
}
bool CanJump(vector<int>& nums){
    return cj(nums, nums.size());
}

//O(n), O(1)
bool canJump(vector<int>& nums) {
    int n = nums.size();
    int target = n - 1;

    for (int i = n - 2; i >= 0; --i) {
        if (nums[i] >= target - i) {
            target = i;
        }
    }

    return target == 0;
}