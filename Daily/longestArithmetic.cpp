#include<vector>
using namespace std;

//Leetcode Longest Arithmetic SubARRAY

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> left(n, 2), right(n, 2); // length of the longest arithmetic
                                             // subArr ending/starting at i
        right[n - 1] = 1;
        left[0] = 1;

        int maxLenUnchanged = 2;
        for (int i = 2; i < n; ++i) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
            maxLenUnchanged = max(left[i], maxLenUnchanged);
        }
        for (int i = n - 3; i >= 0; --i) {
            if (nums[i + 2] - nums[i + 1] == nums[i + 1] - nums[i]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = maxLenUnchanged + 1;
        if (ans >= n)
            return n;

        for (int i = 1; i < n - 1; ++i) {
            int diff = nums[i + 1] - nums[i - 1];
            if (diff % 2 != 0)
                continue;
            int d = diff / 2;
            int len = 3;
            if (i > 1 && nums[i - 1] - nums[i - 2] == d) {
                len += left[i - 1] - 1;
            }
            if (i < n - 2 && nums[i + 2] - nums[i + 1] == d) {
                len += right[i + 1] - 1;
            }
            ans = max(ans, len);
        }
        return ans;
    }
};