#include<vector>
using namespace std;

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