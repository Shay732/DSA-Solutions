#include<unordered_set>
#include<vector>
using namespace std;

//Leetcode 2913. Subarrays Distinct Element Sum of Squares I

//O(n^2), O(n)
int sumCounts(vector<int>& nums) {
    int n = nums.size();
    int sum = 0;
    for(int i = 0; i < n; ++i){
        unordered_set<int> st;
        int distCount = 0;
        for(int j = i; j < n; ++j){
            if(st.find(nums[j]) == st.end()){
                distCount++;
                st.insert(nums[j]);
            }
            sum += distCount * distCount;
        }
    }
    return sum;
}