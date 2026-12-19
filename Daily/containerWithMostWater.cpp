#include<algorithm>
#include<vector>
#include<iostream>
using namespace std;

class Solution {    //O(n), O(1)
public:
    int maxArea(vector<int>& height) {
        int left = 0; 
        int right = height.size() - 1;
        int currArea = (right - left) * min(height[left], height[right]);
        int maxArea = currArea;

        while(left < right){
            if(height[left] <= height[right]) left++;
            else right--;
            currArea = (right - left) * min(height[left], height[right]);
            maxArea = max(maxArea, currArea);
        }

        return maxArea;
    }
};