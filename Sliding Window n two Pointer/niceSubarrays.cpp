#include<vector>
using namespace std;
//Leetcode 1248: Count Number of Nice Subarrays

// Replace all odd numbers with 1 and even with 0
// Transforms the question into finding the number of subarrays with sum ==
// k
int atMost(vector<int>& nums, int goal) {
    if (goal < 0)
        return 0;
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

int numberOfSubarrays(vector<int>& nums, int k) {
    int n = nums.size();
    for (int i = 0; i < n; ++i) {
        nums[i] = nums[i] & 1;
    }
    return numSubarraysWithSum(nums, k);
}