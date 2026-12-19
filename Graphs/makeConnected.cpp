#include<vector>
using namespace std;

//Leetcode 1319. Number of Operations to Make Network Connected

class disjoint_set{
public: 
    vector<int> rank, parent; //O(n) size

    disjoint_set(int n){        //O(n)
        rank.resize(n, 0);
        parent.resize(n);
        for(int i =0; i < n; ++i){
            parent[i] = i;
        }
    }

    int ult_parent(int node){       //O(alpha(n)) both ~ O(1)
        if(parent[node] == node) return node;
        return parent[node] = ult_parent(parent[node]);
    }

    bool union_rank(int u, int v){  //O(alpha(n))
        int ult_u = ult_parent(u);
        int ult_v = ult_parent(v);
        if(ult_u == ult_v) return false;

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
        return true;
    }
};

class Solution {    //O(e * α(n) + n), O(n)
public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        disjoint_set ds(n); 
        int available = 0;
        for(auto& connection: connections){     //O(e * α(n))
            int u = connection[0], v = connection[1];
            int ultP_u = ds.ult_parent(u);
            int ultP_v = ds.ult_parent(v);
            if(ultP_u != ultP_v){
                ds.union_rank(u, v);
            }
            else available++;
        }

        int components = 0;
        for(int i = 0; i < n; ++i){         //O(n)
            if(ds.parent[i] == i){
                components++;
            }
        }

        int needed = components - 1;
        return available >= needed? needed: -1;
    }
};

class Solution1 {
public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        if (connections.size() < n - 1) return -1;

        disjoint_set ds(n);
        int components = n;

        for (const auto& c : connections) {
            if (ds.union_rank(c[0], c[1])) {
                components--;
            }
        }

        return components - 1;
    }
};
