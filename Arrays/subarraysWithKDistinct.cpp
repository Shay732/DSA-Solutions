#include<vector>
#include<iostream>
#include<unordered_set>
#include<unordered_map>
using namespace std;

//Leetcode 992. Subarrays with K Different Integers

//O(n^2), O(1)
int SubarraysWithKDistinct(vector<int>& nums, int k) {
    int n = nums.size();
    int total = 0;
    for (int i = 0; i < n; ++i) {
        unordered_set<int> distinct;
        distinct.insert(nums[i]);
        for (int j = i; j < n; ++j) {
            distinct.insert(nums[j]);

            if (distinct.size() == k) {
                total++;
            }
            else if(distinct.size() > k) break;
        }
    }
    return total;
}

//O(n), O(k)
int atmostk(vector<int>& nums, int k){
    int n = nums.size();
    if(k <= 0) return 0;
    unordered_map<int, int> count; //num, freq
    int total = 0;
    int left = 0; 
    for(int right = 0; right < n; ++right){
        count[nums[right]]++;

        while(count.size() > k){
            auto it = count.find(nums[left++]);
            if(--it->second == 0){
                count.erase(it);
            }
        }

        total += right - left + 1; //all the subarrays including right, starting from [left, right-1]
    }
    return total;
}
//Since we know that nums[i]<=20000, we can use vector instead of hash map
//O(n), O(n)
int atMostk(vector<int>& nums, int k) {
    if (k <= 0)
        return 0;

    int n = nums.size();
    
    vector<int> count(n+1, 0); // num, freq
    int total = 0;
    int left = 0;
    int uniqueElements = 0;
    for (int right = 0; right < n; ++right) {
        if(count[nums[right]]++ == 0) uniqueElements++;

        while (uniqueElements > k) {
            if (--count[nums[left++]] == 0) {
                uniqueElements--;
            }
        }

        total += right - left + 1; // all the subarrays including right,
                                // starting from [left, right]
    }
    return total;
}

int subarraysWithKDistinct(vector<int>& nums, int k){
    return atMostk(nums, k) - atMostk(nums, k-1);
}
int main(){
    vector<int> n = {1,2};
    cout<<atMostk(n, 1);
    return 0;
}