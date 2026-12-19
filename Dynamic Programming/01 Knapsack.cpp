#include<vector>
#include<algorithm>
using namespace std;

//0 - 1 Knapsack


class SolutionMemo{     //NOT WORKING!!
public:
    //return maxValue for weight at most w
    int maxValue(int w, vector<int>& memo, vector<int>& val, vector<int>& wt){
        if(w <= 0) return 0;
        if(memo[w] != 0) return memo[w];
        
        int n = wt.size();
        int a = 0;
        for(int i = 0; i < n; ++i){
            int mv = maxValue(w - wt[i], memo, val, wt) + val[i];
            a = max(mv, a);
        }

        return memo[w] = a;
    } 
    int knapsack(int W, vector<int>& val, vector<int>& wt){
        vector<int> memo(W + 1, 0);
        return maxValue(W, memo, val, wt);
    }
};

class SolutionTab {
public:
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        //max value at given weights

        vector<int> maxVal(W + 1, 0);
        int n = val.size();
        for(int i = 0; i < n; ++i){
            for(int w = W; w >= wt[i]; --w){
                maxVal[w] = max(maxVal[w], val[i] + maxVal[w - wt[i]]);
            }
        }

        return maxVal[W];
    }
};