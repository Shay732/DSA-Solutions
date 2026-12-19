#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;

//A currency has 3 denominations, 1,3,4 minimum number of coins to make a number

int minCoins(int value){
    vector<int> coins(value+1);
    coins[0] = 0;
    coins[1] = 1;
    coins[2] = 2;
    coins[3] = 1;
    coins[4] = 1;
    for(int i = 5; i <= value; ++i){
        coins[i] = min({coins[i-1], coins[i-3], coins[i-4]}) + 1;
    }
    return coins[value];
}


int minCoins(int value) {
    // "value + 1" acts as infinity, because you can never use more than 'value' coins.
    vector<int> dp(value + 1, value + 1);
    dp[0] = 0; // Base case: 0 coins to make 0 cents
    
    vector<int> coins = {1, 3, 4};
    
    for (int i = 1; i <= value; ++i) {
        for (int coin : coins) {
            if (i - coin >= 0) {
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
    }
    
    return dp[value];
}

int main(){
    cout<<minCoins(100);
    return 0;
}
