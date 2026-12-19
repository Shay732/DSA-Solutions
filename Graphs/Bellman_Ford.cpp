#include<climits>
#include<vector>
using namespace std;

//Bellman - Ford        just a dp solution to shortest path
//O(n * e), O(n)
vector<int> Bellman_Ford(int src, int n, vector<vector<int>>& edges){    //O(n*e), O(n)        n is the number of nodes/vertices
    int e = edges.size();
    vector<int> prev(n, INT_MAX);   //vertex, shortestPath
    prev[src] = 0;
    
    for(int i = 0; i < n - 1; ++i){
        vector<int> curr = prev;
        for(const auto& edge: edges){
            int u = edge[0];
            int v = edge[1];
            int w = edge[2];
            if(prev[u] < INT_MAX){
                curr[v] = min(prev[u] + w, curr[v]);
            }
        }
        prev = move(curr);
    }
    return prev;
}