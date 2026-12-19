#include<vector>
using namespace std;

//Leetcode 238. Product of Array Except Self


class Solution1 {        //O(n), O(n)
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans(n);

        vector<pair<int, int>> v(n);
        int preProduct = 1, postProduct = 1; 
        for(int i = 0; i < n; ++i){
            v[i].first = preProduct;
            preProduct *= nums[i];
        }
        for(int i = n - 1; i >= 0; --i){
            v[i].second = postProduct;
            postProduct *= nums[i];
        }

        for(int i = 0; i < n; ++i){
            ans[i] = v[i].first * v[i].second;
        }

        return ans;
    }
};



class Solution {        //O(n), O(1)
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans(n);

        int preProduct = 1, postProduct = 1; 
        for(int i = 0; i < n; ++i){
            ans[i] = preProduct;
            preProduct *= nums[i];
        }
        for(int i = n - 1; i >= 0; --i){
            ans[i] *= postProduct;
            postProduct *= nums[i];
        }

        return ans;
    }
};