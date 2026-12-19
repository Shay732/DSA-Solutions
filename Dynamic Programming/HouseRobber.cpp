#include<vector>
#include<algorithm>
using namespace std;

//Leetcode 198. House Robber

//backtrack [O(2^n), O(n)]
void x(vector<int>& nums, int& money, int& mxMoney, int i){
    if(i >= nums.size()) return;

    //if take, i += 2, else i+=1
    //take current element:
    money += nums[i];
    x(nums, money, mxMoney, i+2);
    mxMoney = max(mxMoney, money);

    //don't take
    money -= nums[i];
    x(nums, money, mxMoney, i+1);
    mxMoney = max(mxMoney, money);
}
int rob(vector<int>& nums){
    int maxMoney = -1;
    int money = 0;
    x(nums, money, maxMoney, 0);
    return maxMoney;
}

//Dynamic Programming
//Tabulation    O(n), O(1)
//The max money from including the nth house is f(n) = max(f(n-1), f(n-2) + nums[n])
int Rob(vector<int>& nums){
    int maxMoney2 = nums[0];    //maxMoney at n-2
    int n = nums.size();
    int maxMoney1 = maxMoney2;     //maxMoney at n-1
    if(n>1){
        maxMoney1 = max(nums[0], nums[1]);
    }

    for(int i = 2; i < n; ++i){
        int currMoney = max(maxMoney1, maxMoney2 + nums[i]);
        maxMoney2 = maxMoney1;
        maxMoney1 = currMoney;
    }
    return maxMoney1;
}

//Memoization
//O(n), O(n)
class SolutionMemo{
public:
    int x(vector<int>& nums, vector<int>& mxMoney, int i){
        if(i == 0) return mxMoney[0];
        if(i == 1) return mxMoney[1];

        if(mxMoney[i-2] == -1){
            mxMoney[i-2] = x(nums, mxMoney, i-2);
        }

        if(mxMoney[i-1] == -1){
            mxMoney[i-1] = x(nums, mxMoney, i-1);
        }

        return max(mxMoney[i-1], mxMoney[i-2] + nums[i]);
    }
    int rob(vector<int>& nums){
        vector<int> mxMoney(nums.size()+1, -1);
        mxMoney[0] = nums[0];
        if(nums.size() > 1) mxMoney[1] = max(nums[0], nums[1]);
        
        return x(nums, mxMoney, nums.size()-1);
    }
};

int main(){
    return 0;
}