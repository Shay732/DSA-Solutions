#include<vector>
using namespace std;

//Leetcode 2778. Sum of Squares of Special Elements
//O(n), O(1)
int sumOfSquares(vector<int>& nums) {
    int n = nums.size();
    int sum = 0;
    for(int i = 0; i < n; ++i){
        int index = i+1;
        if(n % index == 0){
            sum += nums[i] * nums[i];
        }
    }
    return sum;    
}