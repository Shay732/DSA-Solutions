#include<algorithm>
#include<vector>
using namespace std;

//Leetcode 309. Best Time to Buy and SEll Stock with Cooldown

int mp(vector<int>& prices, int day, bool holding, vector<vector<int>>& memo){
    if(day >= prices.size()){
        return 0;
    }

    if(memo[day][holding] != -1) return memo[day][holding];

    int profit = 0;
    if(holding){
        int sell = prices[day] + mp(prices, day + 2, false, memo);
        int dontsell = mp(prices, day + 1, holding, memo);
        profit = max(sell, dontsell);
    }
    else{
        int buy = -prices[day] + mp(prices, day + 1, true, memo);
        int dontbuy = mp(prices, day + 1, holding, memo);
        profit = max(buy, dontbuy);
    }
    return memo[day][holding] = profit;
}

int MaxProfit(vector<int>& prices) {
    int n = prices.size();
    vector<vector<int>> memo(n, vector<int>(2, -1));   
    return mp(prices, 0, false, memo);
}


int maxProfit(vector<int>& prices){
    int n = prices.size();
    int mxHolding = -prices[0];
    int mxNotHolding = 0;
    bool canBuy = true;
    for(int day = 1; day < n; ++day){
        int mxh = mxHolding;
        int mxnh = mxNotHolding;
        int buy = mxNotHolding + prices[day];
        if(canBuy){
            mxNotHolding = max(mxh - prices[day], mxNotHolding);
        }
        if(buy > mxHolding){
            mxHolding = buy;
        }
        
        else canBuy = true;
    }
    return mxNotHolding;
}

int main(){
    return 0;
}