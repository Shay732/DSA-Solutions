#include <iostream>
#include <vector>
#include <climits>
using namespace std;

class SolutionRecursion
{
public:
    void cc(int currAmount, int currCoins, int &fewest, vector<int> &coins, int amount)
    {
        if (currAmount > amount)
            return;
        if (currAmount == amount)
        {
            fewest = min(currCoins, fewest);
            return;
        }

        for (int coin : coins)
        {
            cc(currAmount + coin, currCoins + 1, fewest, coins, amount);
        }
    }
    int coinChange(vector<int> &coins, int amount)
    {
        int fewestCoins = INT_MAX;
        cc(0, 0, fewestCoins, coins, amount);
        return fewestCoins == INT_MAX ? -1 : fewestCoins;
    }
};

class SolutionMemo
{               //O(amount * n), O(amount)
public:
    // return the min coins required for this amount
    int cc(int amount, vector<int> &memo, vector<int> &coins)
    {
        if (amount == 0)
            return 0;
        if (amount < 0)
            return INT_MAX;
        if (memo[amount] != -1)
            return memo[amount];

        int minC = INT_MAX;
        for (int coin : coins)
        {
            int a = cc(amount - coin, memo, coins);
            minC = min(a, minC);
        }

        return memo[amount] = minC == INT_MAX? minC: minC + 1;
    }
    int coinChange(vector<int> &coins, int amount)
    {
        vector<int> memo(amount + 1, -1);
        int minCoins = cc(amount, memo, coins);
        return minCoins == INT_MAX ? -1 : minCoins;
    }
};

class SolutionTab           //O(amount * n), O(amount)
{
public:
    int coinChange(vector<int> &coins, int amount)
    {
        if(amount == 0) return 0;
        vector<int> minCoins(amount + 1, INT_MAX);
        for(int coin: coins){
            if(coin == amount) return 1;
            if(coin < amount)
                minCoins[coin] = 1;
        }

        int n = coins.size();
        for(int a = 0; a < amount + 1; ++a){
            for(int coin: coins){
                if(a <= INT_MAX - coin && a + coin <= amount){
                    int mcCurr = minCoins[a + coin];
                    int mcLast = minCoins[a] == INT_MAX? INT_MAX: minCoins[a] + 1;
                    minCoins[a + coin] = min(mcCurr, mcLast);
                }
            }
        }

        return minCoins[amount] == INT_MAX? -1: minCoins[amount];
    }
};

int main()
{
    SolutionMemo sol;
    vector<int> coins = {2};
    int amount = 3;
    cout << sol.coinChange(coins, amount);
}