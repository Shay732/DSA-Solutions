#include<vector>
#include"disjoint_set.h"
#include<string>
using namespace std;

//Leetcode 721. Accounts Merge

class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        vector<vector<string>> graph;
        int V = 0;
        for(vector<string> account: accounts){
            int a = account.size();
            V += a - 1;
            for(int i = 1; i < a - 1; ++i){
                graph.push_back({account[i], account[i + 1]});
            }
        }

        //created a one - way connection between all emails in one account as given since that is enough to find connected components


    }
};

//Disjoint set

class disjoint_set{
private: 
    vector<int> rank, size, parent; //O(n) size
public:
    disjoint_set(int n){        //O(n)
        rank.resize(n, 0);
        size.resize(n, 1);
        parent.resize(n);
        for(int i =0; i < n; ++i){
            parent[i] = i;
        }
    }

    int ult_parent(int node){       //O(alpha(n)) both ~ O(1)
        if(parent[node] == node) return node;
        return parent[node] = ult_parent(parent[node]);
    }

    void union_rank(int u, int v){  //O(alpha(n))
        int ult_u = ult_parent(u);
        int ult_v = ult_parent(v);
        if(ult_u == ult_v) return;

        if(rank[ult_v] < rank[ult_u]){
            parent[ult_v] = ult_u;
        }
        else if(rank[ult_v] > rank[ult_u]){
            parent[ult_u] = ult_v;
        }
        else{
            parent[ult_u] = ult_v;
            rank[ult_v]++;
        }
    }

    void union_size(int u, int v){      //O(alpha(n))
        int ult_u = ult_parent(u);
        int ult_v = ult_parent(v);
        if(ult_u == ult_v) return;

        if(size[ult_v] < size[ult_u]){
            parent[ult_v] = ult_u;
            size[ult_u] += size[ult_v];
        }
        else{
            parent[ult_u] = ult_v;
            size[ult_v] += size[ult_u];
        }     
    }
};