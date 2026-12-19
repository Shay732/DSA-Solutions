#include<algorithm>
#include<cmath>
#include<iostream>
#include<vector>
using namespace std;

//Leetcode 1049. Last Stone Weight II

//can this be solved greedily?
int GlastStoneWeightII(vector<int>& stones) {
    vector<int> diff;
    sort(stones.begin(), stones.end());

    int n = stones.size();
    int curr = 0;
    for(int i = 0; i < n-1; ++i){
        int diff = abs(stones[i] - stones[i+1]);
        curr = abs(diff - curr);
    }

    return curr;
}

//Dynamic Programming

int rec(vector<int>& stones, int i, int diff, vector<bool> taken, int stonesTaken){
    if(stonesTaken == stones.size()){
        return diff;
    }
    
    if(i == stones.size()){
        vector<int> tempStones;
        for(int j = 0; j < taken.size(); ++j){
            if(taken[j] == 0){
                tempStones.push_back(stones[j]);
            }
        }
        vector<bool> tempTaken(31, 0);
        return rec(tempStones, 0, diff, tempTaken, 0);
    }

    //either take or not
    //take
    int take = 1e9;
    if(!taken[i]){
        int oldDiff = diff;
        int stone = stones[i];
        diff = abs(diff - stones[i]);
        stones[i] = diff;
        taken[i] = true;
        take = rec(stones, i + 1, diff, taken, stonesTaken + 1);
        diff = oldDiff; 
        taken[i] = false;
        stones[i] = stone;
    }

    //don't take
    int dontTake = rec(stones, i + 1, diff, taken, stonesTaken);

    return min(take, dontTake);
}
int lastStoneWeightII(vector<int>& stones){
    vector<bool> taken(31, 0);
    return rec(stones, 0, 0, taken, 0);
}

int main(){
    vector<int> stones = {2,7,4,1, 8 ,1};
    cout<<lastStoneWeightII(stones);
    return 0;
}