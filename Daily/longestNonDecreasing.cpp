#include<vector>
#include<algorithm>
using namespace std;

//Leetcode Longest Non Decreasing Subarray

class Solution1 {    //O(n^2) worst case, O(1)
public:
    int longestS(int i, bool rev, vector<int>& nums) {
        int n = nums.size();
        int len = 1;
        if (rev) {
            for (--i; i >= 0; --i) {
                if (nums[i] <= nums[i + 1])
                    len++;
                else
                    return len;
            }
        } else {
            for (++i; i < n; ++i) {
                if (nums[i] >= nums[i - 1])
                    len++;
                else
                    return len;
            }
        }
        return len;
    }

    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        int longest = 0;
        int currLen = 1;
        for (int i = 1; i < n; ++i) {
            if (nums[i] >= nums[i - 1]) {
                currLen++;
            }

            else {
                if (i + 1 < n && nums[i + 1] >= nums[i - 1]) {
                    longest =
                        max(longest, currLen + 1 + longestS(i + 1, 0, nums));
                } else {
                    longest = max(longest, currLen + 1);
                }
                currLen = 1;
            }
        }

        longest = max(longest, currLen);
        currLen = 1;

        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                currLen++;
            }

            else {
                if (i - 1 >= 0 && nums[i + 1] >= nums[i - 1]) {
                    longest = max(longest, currLen + 1 + longestS(i - 1, 1, nums));
                } else {
                    longest = max(longest, currLen + 1);
                }
                currLen = 1;
            }
        }

        return max(currLen, longest);
    }
};

class Solution{     //O(n), O(n)
public:
    int longestSubarray(vector<int>& nums){
        int n = nums.size();
        if(n <= 2) return n;

        vector<int> left(n, 1);     //longest valid non decreasing subA ending at i(inclusive)
        vector<int> right(n, 1);

        for(int i = 1; i < n; ++i){
            if(nums[i] >= nums[i - 1]){
                left[i] = left[i - 1] + 1;
            }
        }
        for(int i = n - 2; i >= 0; --i){
            if(nums[i] <= nums[i + 1]){
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = max(1 + right[1], 1 + left[n - 2]);
        
        for(int i = 1; i < n-1; ++i){
            if(nums[i + 1] >= nums[i - 1]){
                ans = max(ans, 1 + left[i - 1] + right[i + 1]);
            }
            else{
                ans = max({ans, left[i-1] + 1, right[i+1] + 1});
            }
        }

        return ans;
    }
};


int main(){
    Solution sol;
}