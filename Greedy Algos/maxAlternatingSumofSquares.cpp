#include<algorithm>
#include<vector>
using namespace std;

//Leetcode 3727. Maximum Alternating Sum of Squares

//O(n log n), O(1)
long long MaxAlternatingSum(vector<int>& nums) {
    sort(nums.begin(), nums.end(), [](int a, int b){
        return abs(a) < abs(b);
    });
    
    int n = nums.size();

    long long subtract = 0;
    for(int i = 0; i < n/2; ++i){
        subtract += (long long)nums[i] * nums[i];
    }
    long long add = 0;
    for(int i = n/2; i < n; ++i){
        add += (long long) nums[i] * nums[i];
    }

    return add-subtract;
}

//O(n), O(1)
long long maxAlternatingSum(vector<int>& nums) {
    int n = nums.size();
    int mid = n/2;
    nth_element(nums.begin(), nums.begin() + mid, nums.end(), [](int a, int b){
        return abs(a) < abs(b);
    });
    
    long long subtract = 0;
    for(int i = 0; i < n/2; ++i){
        subtract += (long long)nums[i] * nums[i];
    }
    long long add = 0;
    for(int i = n/2; i < n; ++i){
        add += (long long) nums[i] * nums[i];
    }

    return add-subtract;
}