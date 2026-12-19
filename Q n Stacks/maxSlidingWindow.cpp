#include<vector>
#include<stack>
#include<deque>
#include <iostream>
using namespace std;

//Find the next greater, last greater indidices, if the range between either of them and i is greater
//than k, reduce them. i will be maximum in the ragne right - left - 1
vector<int> nxtgreater(vector<int>& nums){
    int n = nums.size();
    stack<int> s;
    // for(int i: nums) cout<<i<<" ";
    // cout<<endl;
    vector<int> ans(n, n);
    for(int i = 0; i < n; ++i){
        while(!s.empty() && nums[s.top()] <= nums[i]){
            ans[s.top()] = i;
            s.pop();
        }
        s.push(i);
    }
    return ans;
}
vector<int> lstgreater(vector<int>& nums){
    int n = nums.size();
    stack<int> s;
    vector<int> ans(n, -1);
    for(int i = n-1; i >= 0; --i){
        while(!s.empty() && nums[s.top()] < nums[i]){
            ans[s.top()] = i;
            s.pop();
        }
        s.push(i);
    }
    return ans;
}
vector<int> max_SlidingWindow(vector<int>& nums, int k) {
    int n = nums.size();
    vector<int> ans;
    vector<int> nextgreater = nxtgreater(nums);
    vector<int> lastgreater = lstgreater(nums);
    for(int i = 0; i < n; ++i){
        int right = nextgreater[i] - i >k? k+i: nextgreater[i];
        int left = i - lastgreater[i] >k? i-k: lastgreater[i];
        int range = right - left - 1; //inclusive range in which the current element is the greatest
        if(range >= k){
            for(int j = 0; j < range-k+1; ++j){
                ans.push_back(nums[i]);
            }
        }
    }
    return ans;
}


//An index j is not in the window if i >= j+k where i is the current index being added to the window
//Use deque to keep track of the maximum, if a number greater than previous numbers(in the window) is encountered, 
//the numbers before it are of no use
//O(n), O(k)
vector<int> maxSlidingWindow(vector<int>& nums, int k){
    int n = nums.size();
    deque<int> dq;
    vector<int> ans;
    for(int i = 0; i < n; ++i){
        if(!dq.empty() && i >= dq.front() + k){
            dq.pop_front();
        }

        while(nums[dq.back()] <= nums[i]){
            dq.pop_back();
        }

        dq.push_back(i);

        if(i>=k-1) ans.push_back(nums[dq.front()]);
    }
    return ans;
}

int main(){
    vector<int> a = {9,11,13,16};
    vector<int> b = maxSlidingWindow(a, 2);
    for(int i: b) {
        cout<<i<<" ";
    }
}