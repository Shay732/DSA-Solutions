#include<vector>
#include<iostream>
using namespace std;

//Leetcode 167. Two Sum II - Input Array is SORTED

class Solution {    //O(n), O(1)
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int left = 0, right = numbers.size() - 1;
        while(left < right){
            int num1 = numbers[left];
            int num2 = numbers[right];
            if(num1 + num2 == target){
                return {left + 1, right + 1};
            }

            else if(num1 + num2 < target){
                left++;
            }
            else right--;
        }
    }
};

int main(){
    Solution sol;
    vector<int> nums = {2,3,4};
    vector<int> res = sol.twoSum(nums, 6);
    for(int i: res) cout<<i << " ";
    cout<<endl;
    return 0;
}