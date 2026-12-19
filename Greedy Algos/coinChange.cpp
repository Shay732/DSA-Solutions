#include<algorithm>
#include<vector>
using namespace std;

//leetcode 322. Coin Change

int coinChange(vector<int>& coins, int amount){
    sort(coins.begin(), coins.end());
    int money = 0; int i = coins.size() - 1;
    int count = 0;
    while(money < amount){
        if(money + coins[i] <= amount){
            money += coins[i];
            count++;
        }

        else if(i > 0){
            i--;
        }

        else break;
    }
    return money == amount? count: -1;
}