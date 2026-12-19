#include<vector>
#include"disjoint_set.h"
#include<string>
#include<algorithm>
#include<unordered_map>
using namespace std;

//Leetcode 721. Accounts Merge

//m: total emails across all accounts, l: avg length of emails, n: no of accounts
class Solution {    //O(l*(m*α(n) + mlogm)), O(m + n)
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();
        disjoint_set ds(n);     //each acc in accounts is a vertex
        unordered_map<string, int> acc;     //O(m) space
        
        for(int i = 0; i < n; ++i){     //O(m*α(n)*l)
            auto& account = accounts[i];
            for(int j = 1; j < account.size(); ++j){
                string email = account[j];
                if(acc.count(email)){
                    ds.union_rank(acc[email], i);
                }
                else acc[email] = i;
            }
        }

        //now the same accounts have the same ultimate parents
        vector<vector<string>> res1(n);     //O(n), O(n)
        for(auto& it: acc){
            int ind = ds.ult_parent(it.second); //O(α(n))
            res1[ind].push_back(it.first);      //O(l)
        }

        vector<vector<string>> res;
        for(int i = 0; i < n; ++i){         // O(l * mlogm)
            if(!res1[i].empty()){
                res.push_back({accounts[i][0]});
                sort(res1[i].begin(), res1[i].end());
                res.back().insert(res.back().end(), res1[i].begin(), res1[i].end());
            }
        }

        return res;
    }
};