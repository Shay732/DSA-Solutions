#include<vector>
#include<algorithm>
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