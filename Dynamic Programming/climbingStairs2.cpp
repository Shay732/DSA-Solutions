#include<algorithm>
#include<climits>
#include<vector>
using namespace std;


class Solution {
public:
    int minCost(int step, vector<int>& memo, int n, vector<int>& costs) {
        if (step >= n) {
            return 0;
        }
        if (memo[step] != -1) {
            return memo[step];
        }

        int mc = 1e9;
        for (int i = 1; i <= 3 && step + i <= n; ++i) {
            int jumpCost = costs[i + step - 1] + i * i;
            int TotalCost = jumpCost + minCost(step + i, memo, n, costs);
            mc = min(mc, TotalCost);
        }

        return memo[step] = mc;
    }

    int climbStairs(int n, vector<int>& costs) {
        vector<int> memo(n + 1, -1);
        return minCost(0, memo, n, costs);
    }
};