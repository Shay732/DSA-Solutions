#include <vector>
#include<climits>
using namespace std;

//Leetcode 3903: Smallest Stable Index I
//Store min scores beforehand
//O(n), O(n)
int FirstStableIndex(vector<int>& nums, int k) {
    int n = nums.size();
    int minEle = INT_MAX; int maxEle = INT_MIN;
    vector<int> minAfter(n, -1);
    for(int i = n-1; i >= 0; --i){
        minEle = min(minEle, nums[i]);
        minAfter[i] = minEle;
    }

    for(int j = 0; j < n; ++j){
        maxEle = max(maxEle, nums[j]);
        int iScore = maxEle - minAfter[j];
        if(iScore <= k){
            return j;
        }
    }
    return -1;
}


