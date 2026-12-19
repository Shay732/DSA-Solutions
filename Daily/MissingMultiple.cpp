#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

// Leetcode 3718
// O(n), O(n)
int missingMultiple(vector<int> &nums, int k){
    int n = nums.size();
    unordered_map<int, bool> multiplePresent;
    for (int i : nums)
    {
        if (i % k == 0)
        {
            multiplePresent[i / k] = true;
        }
    }
    int j = 1;
    while (multiplePresent.count(j))
    {
        j++;
    }
    return j * k;
}

// O(N), O(N), vector
int missingmultiple(vector<int> &nums, int k){
    int n = nums.size();
    if (n == 0)
        return k;
    int maxele = nums[0];
    for (int i : nums)
    {
        maxele = max(maxele, i);
    }
    // vector<bool> multiplePresent(maxele/k + 2, false); time complexity: O(2*N + maxele/k) ie roughly O(N) or O(maxele) depending on which is bigger
    vector<bool> multiplePresent(n + 1, false);
    multiplePresent[0] = true;

    for (int i : nums)
    {
        if (i % k == 0)
        {
            int a = i / k;
            if (a < n + 1)
                multiplePresent[i / k] = true;
        }
    }

    int j = 1;
    while (multiplePresent[j])
        j++;
    return j * k;
}

// Optimal, O(N), O(1)
int missing_multiple(vector<int> &nums, int k){
    int n = nums.size();
    for (int i = 0; i < n; ++i){
        while (nums[i] <= n*k && nums[i] % k == 0){
            int index = nums[i] / k - 1;
            
            if(nums[i] == nums[index]) break;
            swap(nums[i], nums[index]);
        }
    }

    // for (int a : nums) cout << a << " ";
    // cout << endl;

    for (int j = 0; j < n; ++j){
        if (nums[j] != (j+1)*k){    //nums[j] % k != 0 || nums[j] / k != j + 1){
            return (j + 1) * k;
        }
    }
    return (n + 1) * k;
}

int main()
{
    vector<int> a = {61, 70, 78, 65, 13, 17, 69}; //61, 70, 17, 13, 65, 78, 69
    cout << missing_multiple(a, 13);
    return 0;
}