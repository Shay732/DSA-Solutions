#include<algorithm>
#include<vector>
using namespace std;

//Leetcode 123. Best Time to Buy and Sell Stock III

void Mp(vector<int>& prices, int bought, int day, int& max_profit, int curr_profit, int transactions){
    if(transactions >= 2 || day == prices.size()){
        max_profit = max(max_profit, curr_profit);
        return;
    }

    //if already bought something, either sell on this day or not
    if(bought != -1){
        //sell
        int profit = prices[day] - bought;
        //max_profit = max(profit, max_profit);
        Mp(prices, -1, day, max_profit, curr_profit + profit, transactions + 1);       //same day because we can buy on the same day
        
        //not sell
        Mp(prices, bought, day+1, max_profit, curr_profit, transactions);
    }

    else{       //bought nothing, either buy on this day or not
        //buy
        Mp(prices, prices[day], day+1, max_profit, curr_profit, transactions);
        //don't buy
        Mp(prices, -1, day+1, max_profit, curr_profit, transactions);
    }
}
int MaxProfit(vector<int>& prices) {
    int max_profit = 0; 
    Mp(prices, -1, 0, max_profit, 0, 0);
    return max_profit;
}

//O(n), O(n)
int mp(vector<int>& prices, bool holding, int day, int transactions, vector<vector<vector<int>>>& memo){
    if(transactions >= 2 || day >= prices.size()){
        return 0;
    }

    if(memo[day][holding][transactions] != -1) return memo[day][holding][transactions];

    int profit = 0;
    if(holding){
        int sell = prices[day] + mp(prices, 0, day + 1, transactions + 1, memo);
        int dontSell = mp(prices, 1, day + 1, transactions, memo);
        profit = max(sell, dontSell);
    }

    else{
        int buy = -prices[day] + mp(prices, 1, day + 1, transactions, memo);
        int dontBuy = mp(prices, 0, day + 1, transactions, memo);
        profit = max(buy, dontBuy);
    }

    return memo[day][holding][transactions] = profit;
}
int maxProfit(vector<int>& prices){
    int n = prices.size();
    vector<vector<vector<int>>> memo(n, vector<vector<int>>(2, vector<int>(3, -1)));
    return mp(prices, 0, 0, 0, memo);
}

//Tabulation
int maxProfiT(vector<int>& prices){
    int n = prices.size();
    int mxLstHolding = -prices[0];      //transactions 0, holding
    int mxLstNotHolding = 0;            //t 0, NH
    int mxLstHoldingT = -prices[0];     //transactions 1, H
    int mxLstNotHoldingT = 0;           //t 1, NH
    int mx = 0;
    for(int i = 1; i < n; ++i){
        //sell
        int s1 = mxLstHolding + prices[i];  //transaction = 1, NH
        int s2 = mxLstHoldingT + prices[i];     //transaction = 2, NH
        //dontSell
        int ns1 = mxLstHolding;     //transaction = 0, H
        int ns2 = mxLstHoldingT;    //transaction = 1, H

        //buy
        int b1 = mxLstNotHolding - prices[i];   //transaction = 0, H
        int b2 = mxLstNotHoldingT - prices[i];  //transaction = 1, H
        //dontBuy
        int nb1 = mxLstNotHolding;      //transaction = 0, NH
        int nb2 = mxLstNotHoldingT;     //transaction = 1, NH

        mx = max(s2, mx);
        mxLstHolding = max(ns1, b1);
        mxLstHoldingT = max(ns2, b2);
        mxLstNotHolding = nb1;
        mxLstNotHoldingT = max(s1, nb2);
    }
    return max({mx, mxLstHolding, mxLstHoldingT, mxLstNotHolding, mxLstNotHoldingT});
}