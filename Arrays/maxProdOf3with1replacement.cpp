#include<vector>
#include<algorithm>
#include<iostream>
#include<cmath>
using namespace std;

//Leetcode 3732. Maximum Product of Three ELements After One Replacement

class Solution {        //O(n), O(1)
public:
    long long maxProduct(vector<int>& nums) {
        long long largest = 0, secLargest = 0;
        for (int num : nums) {
            if (abs(num) > abs(secLargest)) {
                secLargest = num;
                if (abs(secLargest) > abs(largest))
                    swap(secLargest, largest);
            }
        }
        return abs(1e5 * largest * secLargest);
    }
};

int main(){
    Solution sol;
    vector<int> nums = {1,2,3,4,5};
    cout<<sol.maxProduct(nums);
}