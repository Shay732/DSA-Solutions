#include<vector>
#include<queue>
#include<algorithm>
#include"disjoint_set.h"
using namespace std;

//Minimum Spanning Tree Algos

class Solution {
  public:
    int primMST(vector<vector<vector<int>>> &adj) {     //adj[u] = {{v1, w1}, {v2, w2}, ...}
        int n = adj.size();
        vector<bool> visited(n, false);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        int totalEdgeWeight = 0;

        minHeap.push({0, 0});

        while(!minHeap.empty()){
            auto [u, w] = minHeap.top();
            minHeap.pop();

            if(visited[u]) continue;

            visited[u] = true;
            totalEdgeWeight += w;

            for(auto& edge: adj[u]){
                int v = edge[0];
                int wt = edge[1];
                if(!visited[v]) minHeap.push({wt, v});
            }
        }

        return totalEdgeWeight;
    }

    int KruskalMST(int V, vector<vector<int>> &edges){      //edge: edges are [u, v, w]
        sort(edges.begin(), edges.end(), [](const auto& a, const auto& b){
            return a[2] < b[2];
        });
    
        int totalWeight = 0;
        disjoint_set ds(V);

        for(vector<int>& edge: edges){
            int u = edge[0];
            int v = edge[1];
            int w = edge[2];

            if(ds.ult_parent(u) != ds.ult_parent(v)){   //if both not on the same component
                totalWeight += w;
                ds.union_rank(u, v);
            }
        }

        return totalWeight;
    }
};