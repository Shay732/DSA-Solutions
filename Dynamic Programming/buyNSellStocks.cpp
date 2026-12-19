#include<algorithm>
#include<vector>
using namespace std;

//Leetcode 121. Best Time to Buy and Sell Stock
//O(n), O(1)    space optimized
int maxProfit(vector<int>& prices) {
    int n = prices.size();
    int maxP = 0;
    int minPrice = prices[0];
    for (int i = 1; i < n; ++i) {
        int currProfit = prices[i] - minPrice;
        maxP = max(currProfit, maxP);
        minPrice = min(minPrice, prices[i]);
    }
    return maxP;
}

//OR
int MaxProfit(vector<int>& prices){
    int n = prices.size();
    int max_profit = 0;
    int currProfit = 0;
    for(int i = 1; i < n; ++i){
        currProfit = max(0, currProfit) + prices[i]-prices[i-1];    //profit if sold on ith day, RHS currProfit is the profit if sold on i-1)th day
        max_profit = max(max_profit, currProfit);
    }
    return max_profit;
}