#include<iostream>
#include<vector>
using namespace std;

//Leetcode 1004: Max Consecutive Ones III

//O(N), O(1)
//keep counting until we have encountered k zeroes, then move the left pointer until it passes the first zero
int longestOnes(vector<int>& nums, int k) {
    int n = nums.size();
    int left = 0;
    int count = 0;
    //int lastseen0 = -1;
    int maxlen = 0;
    for(int right = 0; right<n; ++right){
        //cout<<maxlen<<" "<<left<<" "<<right<<" "<<count<<endl;
        if(nums[right] == 0 && count >= k){
            while(nums[left] == 1) left++;
            left++;
            count --;
        }
        if(nums[right] == 0) count++;
        maxlen = max(maxlen, right - left + 1);
    }
    return maxlen;
}

//same, cleaner
int longestones(vector<int>& nums, int k){
    int n = nums.size();
    int left = 0, count = 0, maxlen = 0;
    for(int right = 0; right < n; ++right){
        if(nums[right] == 0) count++;

        while(count > k){
            if(nums[left] == 0) count--;
            left++;
        }

        maxlen = max(maxlen, right - left + 1);
    }
    return maxlen;
}

int main(){
    vector<int> nums = {0,0,1,1,0,0,1,1,1,0,1,1,0,0,0,1,1,1,1};
    cout<<longestOnes(nums, 3);
    return 0;
}

