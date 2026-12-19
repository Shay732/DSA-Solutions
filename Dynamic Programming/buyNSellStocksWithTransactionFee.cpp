#include<vector>
using namespace std;

//Leetcode 714. Best Time to Buy and Sell Stock with Transaction Fee


//Return the max profit starting from 'day' given the holding status
int mp(vector<int>& prices, int fee, int day, bool holding, vector<vector<int>>& memo){
    if(day == prices.size()){
        return 0;
    }

    if(memo[day][holding] != -1){
        return memo[day][holding];
    }

    int profit = 0;
    if(holding){
        //sell or dont
        int sell = prices[day] - fee + mp(prices, fee, day + 1, false, memo);
        int dontsell = mp(prices, fee, day + 1, holding, memo);
        profit = max(sell, dontsell);
    }

    else{
        int buy = -prices[day] + mp(prices, fee, day + 1, true, memo);
        int dontbuy = mp(prices, fee, day + 1, holding, memo);
        profit = max(buy, dontbuy);
    }

    return memo[day][holding] = profit;
}
//O(n), O(n)
int MaxProfit(vector<int>& prices, int fee) {
    int n = prices.size();
    vector<vector<int>> memo(n, vector<int>(2, -1));
    return mp(prices, fee, 0, false, memo);
}

//O(n), O(1)
int maxProfit(vector<int>& prices, int fee){
    int maxLastDayHolding = -prices[0];
    int maxLastDayNotHolding = 0;
    int n = prices.size();
    
    for(int i = 1; i < n; ++i){
        int mldh = maxLastDayHolding;
        maxLastDayHolding = max(maxLastDayHolding, maxLastDayNotHolding - prices[i]);
        maxLastDayNotHolding = max(maxLastDayNotHolding, mldh + prices[i] - fee);
    }

    return maxLastDayNotHolding;
}
