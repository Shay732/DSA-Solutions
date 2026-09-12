#include <vector>
#include<unordered_map>
#include<iostream>
using namespace std;

//Leetcode 930: Binary Subarrays With Sum
//O(N), O(1)
int atMost(vector<int>& nums, int goal) {
    if (goal < 0) return 0;
    int n = nums.size();
    int left = 0;
    int sum = 0;
    int ans = 0;
    for (int right = 0; right < n; ++right) {
        sum += nums[right];

        while (sum > goal) {
            sum -= nums[left];
            left++;
        }
        // every subarray formed from left to right that includes right
        // including right gives sum == goal
        // so the sum of each such subarray: sum <= goal
        ans += right - left + 1;
    }
    return ans;
}
int numSubarraysWithSum(vector<int>& nums, int goal) {
    return atMost(nums, goal) - atMost(nums, goal - 1);
}

//Using prefix sum, works for negative values in the array too
//O(n), O(n)
int NumSubarraysWithSum(vector<int>& nums, int goal){
    int n = nums.size();
    int total = 0;
    int currentsum = 0;
    unordered_map<int, int> count_presum;
    count_presum[0] = 1; //prefix sum 0 even before starting
    //if current sum - goal == any prefix sum, the subarray in between the end of that prefix and the current index adds to goal
    for(int num: nums){
        currentsum += num;
        if(count_presum.count(currentsum - goal)){
            total += count_presum[currentsum - goal];
        }
        count_presum[currentsum]++;
    }
    return total;
}

int main(){
    vector<int> v = {1,0,1,0,1};
    cout<<NumSubarraysWithSum(v, 2);
}