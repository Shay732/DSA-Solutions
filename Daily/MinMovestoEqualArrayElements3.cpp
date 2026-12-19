#include<vector>
#include<iostream>
using namespace std;

//Leetcode 3736. Minimum Moves to Equal Array Elements III

class Solution {
public:
//O(n), O(1)
    int minMoves(vector<int>& nums) {
        int n = nums.size();
        int maxnum = 0;
        int count = 0;
        for(int i = 0; i < n; ++i){
            int num = nums[i];
            if(num > maxnum){
                count += i * (num - maxnum);
                maxnum = num;
            }
            else{
                count += maxnum - num;
            }
        }
        return count;
    }
};


int main(){
    vector<int> nums = {4,4,5};
    Solution sol;
    cout<<sol.minMoves(nums);
    return 0;
}