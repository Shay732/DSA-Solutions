#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;

// Leetcode 347. Top K Frequent Elements

class Solution1
{ // O(n + ulogu + klogu), O(u)  u is no of unique elements => worst case O(nlogn), O(n)
public:
    vector<int> topKFrequent(vector<int> &nums, int k)
    {
        priority_queue<pair<int, int>, vector<pair<int, int>>> maxHeap;
        unordered_map<int, int> freq;

        for (int num : nums)
        {
            freq[num]++;
        }

        for (auto &it : freq)
        {
            maxHeap.push({it.second, it.first});
        }

        vector<int> ans;
        for (int i = 0; i < k; ++i)
        {
            ans.push_back(maxHeap.top().second);
            maxHeap.pop();
        }

        return ans;
    }
};

class Solution { // O(n), O(n)
public:
    // since it is guaranteed that the answer is unique, we can use bucket sort
    // by frequency and we don't have to sort further
    vector<int> topKFrequent(vector<int>& nums, int k) {
        int n = nums.size();
        int mxFreq = 0;
        unordered_map<int, int> freq;
        for (int num : nums) {
            mxFreq = max(mxFreq, ++freq[num]);
        }

        int u = freq.size();
        vector<vector<int>> bucket(mxFreq + 1);

        for (auto& it : freq) {
            bucket[it.second].push_back(it.first); // bucket[freq] = {eles}
        }

        vector<int> ans;
        ans.reserve(k);
    
        for (int i = mxFreq; i >= 1; --i) {
            for (int ele : bucket[i]) {
                ans.push_back(ele);
                if ((int)ans.size() == k)
                    return ans;
            }
        }
        return ans;
    }
};

int main()
{
    Solution sol;
    vector<int> nums = {1};
    int k = 1;
    vector<int> ans = sol.topKFrequent(nums, k);
    for (int i : ans)
    {
        cout << i << " ";
    }
    cout << endl;
}