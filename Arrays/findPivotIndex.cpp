#include<vector>
using namespace std;

//Leetcode 724. Find Pivot Index

class SolutionA {    //O(n^2)
public:
    int pivotIndex(vector<int>& nums) {
        int n = nums.size();
        for(int i = 0; i < n; ++i){
            int sum = 0;
            for(int j = 0; j < n; ++j){
                if(j < i){
                    sum += nums[j];
                }
                else if(j > i){
                    sum -= nums[j];
                }
            }
            if(sum == 0) return i;
        }
        return -1;
    }
};

class Solution{     //O(n)
public:
    int pivotIndex(vector<int>& nums){
        int n = nums.size();
        int totalSum = 0;
        for(int num: nums) totalSum += num;

        int currSum = 0;
        for(int i = 0; i < n; ++i){
            if((totalSum - nums[i]) == 2 * currSum){
                return i;
            }
            currSum += nums[i];
        }
        return -1;
    }
};