#include <unordered_set>
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Solution
{
public:
    vector<vector<string>> findMismatchedSegments(string s1, string s2)
    {
        string a;
        string b;
        vector<vector<string>> ans;
        int n = s1.size();
        for (int i = 0; i < n; ++i)
        {
            if (s1[i] != s2[i])
            {
                a.push_back(s1[i]);
                b.push_back(s2[i]);
            }
            else if (a.size() > 0)
            {
                ans.push_back({a, b});
                a = "";
                b = "";
            }
        }
        if ((int)a.size() > 0)
            ans.push_back({a, b});
        return ans;
    }

    // first find the non decreasing portion of target starting from the back end
    int countSuffixA(vector<int> &nums, vector<int> &target)
    {
        int n = nums.size();
        int count = 0;
        vector<int> numsC = nums;
        for (int i = 0; i < n; ++i)
        {
            sort(numsC.begin() + i, numsC.end(), [](int a, int b)
                 { return a >= b; });
            count += numsC == target;
            numsC = nums;
        }

        return count;
    }

    int countSuffix(vector<int> &nums, vector<int> &target)
    {
        int n = nums.size();
        int equalUpto = -1; // from 0 to this(inclusive) index
        for (int i = 0; i < n; ++i)
        {
            if (nums[i] == target[i])
            {
                equalUpto = i;
            }
            else
                break;
        }

        // now check if the same elements present in the rest of the arrays
        unordered_set<int> numst;
        unordered_set<int> tst;
        for (int i = equalUpto + 1; i < n; ++i)
        {
            numst.insert(nums[i]);
            tst.insert(target[i]);
        }

        if (numst != tst)
            return 0;

        int targetSortedFrom = -1;
        int b = target.back();
        for(int i = n-2; i >=0; --i){
            if(target[i] >= b){
                targetSortedFrom = i;
            }
            else break;
        }
        if(targetSortedFrom == n-1) return nums == target;
        if(targetSortedFrom > equalUpto + 1){
            numst = {};
            tst = {};
            for(int i = targetSortedFrom; i < n; ++i){
                numst.insert(nums[i]);
                tst.insert(target[i]);
            }
            if(numst != tst) return 0;
        }

        // now figure out what part of the [0, equalUpto] is already in non increasing
        int a = equalUpto > -1? nums[equalUpto]: 1e9;
        int desc = equalUpto > -1? 1: 0; // the element at equalUpto is sorted in non increasing
        for (int i = equalUpto - 1; i >= 0; --i)
        {
            if (nums[i] >= a)
            {
                desc++;
            }
            a = nums[i];
        }
        cout << "e " << equalUpto << endl;
        //now the answer is desc + the number of indices in non increasing in target from equalUpto
        int aff = nums[equalUpto + 1];
        int cc = 0;
        for(int i = equalUpto + 1; i < n; ++i){
            if(nums[i] <= aff){
                cc++;
                aff = nums[i];
            }
            else break;
        }
        return cc + desc;
    }
};

int main()
{
    Solution sol;
    vector<int> nums = {7,6,8};
    vector<int> target = {8,6,7};
    cout << sol.countSuffix(nums, target);
    return 0;
}