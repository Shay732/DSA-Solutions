#include<vector>
#include<algorithm>
using namespace std;

//Leetcode 188. Best Time to Buy and Sell Stock IV

//returns the max profit that can be made starting on 'day' given the holding stsatus, no of transactions made
int mp(const int k, vector<int>& prices, int day, bool holding, int transactions, vector<vector<vector<int>>>& memo){
    if(transactions >= k || day >= prices.size()){
        return 0;
    }

    if(memo[day][transactions][holding] != -1){
        return memo[day][transactions][holding];
    }

    int profit = 0;

    if(holding){
        //either sell or not
        int sell = prices[day] + mp(k, prices, day + 1, false, transactions + 1, memo);
        int dontsell = mp(k, prices, day + 1, true, transactions, memo);
        profit = max(sell, dontsell);    
    }

    else{
        int buy = -prices[day] + mp(k, prices, day + 1, true, transactions, memo);
        int dontbuy = mp(k, prices, day + 1, false, transactions, memo);
        profit = max(buy, dontbuy);
    }

    return memo[day][transactions][holding] = profit;
}
//O(n * min(n, k)), O(n * min(n,k))    
int MaxProfit(int k, vector<int>& prices) {
    int n = prices.size();
    if(k >= n/2){
        //greedy
        int profit = 0;
        for(int i = 1; i < n; ++i){
            if(prices[i] > prices[i - 1]){
                profit += prices[i] - prices[i - 1];
            }
        }
        return profit;
    }

    vector<vector<vector<int>>> memo(n, vector<vector<int>>(k, vector<int>(2, -1)));
    return mp(k, prices, 0, false, 0, memo);
}

//Tabulation
//O(n*k), O(k)      {can add the same greedy for k >= n/2 to get O(n * min(n, k))}
int maxProfit(int k, vector<int>& prices){
    int n = prices.size();
    vector<int> mxLstHolding(k + 1, -1e9);     //mxLstHolding[j] is the maximum profit that can be made up to jth day given you are holding on that day
    mxLstHolding[0] = -prices[0];       //if holding on first day, -prices[0] is the max profit
    vector<int> mxLstNotHolding(k + 1, 0);  //mxLstNotHolding[j] is the max profit up to jth day given not holding on that day
    for(int i = 1; i < n; ++i){
        for(int j = 0; j <= k; ++j){    //the vectors mxLstHolding and mxLstNotHolding store values of the last day until updated today
            mxLstHolding[j] = max(mxLstNotHolding[j] - prices[i], mxLstHolding[j]);            //max(notholding the previous day + buying today, holding + not buying)
            if(j > 0) mxLstNotHolding[j] = max(mxLstHolding[j - 1] + prices[i], mxLstNotHolding[j]);       //max(holding last day + selling today(transaction == j-1), not hlding last day)
        }
    }
    return *max_element(mxLstNotHolding.begin(), mxLstNotHolding.end());
}