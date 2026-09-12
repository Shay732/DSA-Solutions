#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
using namespace std;

//Leetcode 2104: Sum of Subarray Ranges

//Simply add the ranges for all possible subarrays
//O(N^2), O(N)
long long subArrayRanges(vector<int>& nums){
    int n = nums.size();
    long long rangesum = 0;
    for(int i = 0; i<n; ++i){
        int maxele = nums[i];
        int minele = nums[i];
        for(int j = i; j<n; ++j){
            minele = min(minele, nums[j]);
            maxele = max(maxele, nums[j]);
            rangesum += maxele - minele;
        }
    }
    return rangesum;
}

//Using monotonic stack
//O(N), O(N)
long long subarrayranges(vector<int>& nums){
    // sum(maxes-mins) = sum(maxes) - sum(mins)
    //for every nums[i], count the number of subarrays it is 
    // min and max in
    //it is min in every subarray formed using elements before
    //first smaller on both sides
    //max between first greater
    int n = nums.size();
    stack<int> ng, ns, ls, lg;
    vector<int> nxtgreater(n, n);
    vector<int> nxtsmaller(n, n);
    vector<int> lastsmaller(n, -1);
    vector<int> lastgreater(n, -1);
    for(int i = 0; i<n; ++i){
        while(!ng.empty() && nums[ng.top()] < nums[i]){
            nxtgreater[ng.top()] = i;
            ng.pop();
        }
        ng.push(i);

        while(!ns.empty() && nums[ns.top()] > nums[i]){
            nxtsmaller[ns.top()] = i;
            ns.pop();
        }
        ns.push(i);
    }
    for(int i = n-1; i >= 0; --i){
        while(!ls.empty() && nums[ls.top()] >= nums[i]){
            lastsmaller[ls.top()] = i;
            ls.pop();
        }
        ls.push(i);

        while(!lg.empty() && nums[lg.top()] <= nums[i]){
            lastgreater[lg.top()] = i;
            lg.pop();
        }
        lg.push(i);
    }

    long long maxsum = 0, minsum = 0;
    for(int i = 0; i < n; ++i){
        long long maxin = (nxtgreater[i] - i) * (i - lastgreater[i]);
        long long minin = (nxtsmaller[i] - i) * (i - lastsmaller[i]);
        maxsum += maxin * nums[i];
        minsum += minin * nums[i];
    }

    return maxsum - minsum;
}


int main(){
    vector<int> v = {4,-2,-3,4,1};
    cout<<subarrayranges(v);
    return 0;
}