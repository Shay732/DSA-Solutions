#include<vector>
#include<iostream>
using namespace std;

//Leetcode 122. Best Time to Buy and Sell Stock II

//Buy and sell everytime the next day price is higher than today
//O(n), O(1)    greedy solution
int maxProfit(vector<int>& prices){
    int profit = 0;
    int n = prices.size();
    for(int i = 0; i < n-1; ++i){
        if(prices[i+1] > prices[i]){
            profit += prices[i+1] - prices[i];
        }
    }
    return profit;
}

//O(2^n), O(n) recursion
void Mp(vector<int>& prices, int bought, int day, int& max_profit, int curr_profit){
    if(day == prices.size()){
        max_profit = max(max_profit, curr_profit);
        return;
    }

    //if already bought something, either sell on this day or not
    if(bought != -1){
        //sell
        int profit = prices[day] - bought;
        //max_profit = max(profit, max_profit);
        Mp(prices, -1, day, max_profit, curr_profit + profit);       //same day because we can buy on the same day
        
        //not sell
        Mp(prices, bought, day+1, max_profit, curr_profit);
    }

    else{       //bought nothing, either buy on this day or not
        //buy
        Mp(prices, prices[day], day+1, max_profit, curr_profit);
        //don't buy
        Mp(prices, -1, day+1, max_profit, curr_profit);
    }
}
int MaxProfit(vector<int>& prices) {
    int max_profit = 0; 
    Mp(prices, -1, 0, max_profit, 0);
    return max_profit;
}

//return max money from day to prices.back()
//O(n), O(n)
int mp(vector<int>& prices, int day, bool holding, vector<vector<int>>& memo){
    if(day >= prices.size()) return 0;

    if(memo[day][holding] != -1) return memo[day][holding];

    int profit = 0;

    if(holding){
        //either sell or not
        int sell = prices[day] + mp(prices, day+1, false, memo);
        int dont_sell = mp(prices, day+1, true, memo);
        profit = max(sell, dont_sell);
    }

    else{
        //either buy or not
        int buy = -prices[day] + mp(prices, day+1, true, memo);
        int dont_buy = mp(prices, day+1, false, memo);
        profit = max(buy, dont_buy);
    }

    return memo[day][holding] = profit;
}
int max_Profit(vector<int>& prices){
    int n = prices.size();
    vector<vector<int>> memo(n, vector<int>(2, -1));
    return mp(prices, 0, false, memo);
}

//Tabulation
//O(n), O(1)
int MAxProfit(vector<int>& prices){
    int n = prices.size();
    int maxLastDayHolding = -prices[0];
    int maxLastDayNotHolding = 0;

    for(int day = 1; day < n; ++day){
        //if holding, can sell or not
        int sell = prices[day] + maxLastDayHolding; //now not holding
        int dontsell = maxLastDayHolding; //Still holding
        //if not holding, can buy or not
        int buy = -prices[day] + maxLastDayNotHolding;  //holding
        int dontbuy = maxLastDayNotHolding; //not holding

        maxLastDayHolding = max(dontsell, buy);
        maxLastDayNotHolding = max(sell, dontbuy);
    }
    return max(maxLastDayHolding, maxLastDayNotHolding);
}

int main(){
    vector<int> prices = {7,1,5,3,6,4};
    cout<<maxProfit(prices);
    return 0;
}