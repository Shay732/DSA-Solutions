#include<vector>
using namespace std;

//Connected Components

//O(E), O(1) adjList
vector<vector<int>> adjList(int V, const vector<vector<int>>& edges){
    vector<vector<int>> adj(V);
    for(auto edge: edges){
        int u = edge[0];
        int v = edge[1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    return adj;
}

void traverse(const vector<vector<int>>& adj, vector<bool>& visited, int node){
    visited[node] = true;
    for(int neighbour: adj[node]){
        if(!visited[neighbour]){
            traverse(adj, visited, neighbour);
        }
    }
}

//O(V + E), O(V + E)
int findNumberOfComponent(int V, const vector<vector<int>> &edges) {
    vector<vector<int>> adj = adjList(V, edges);
    vector<bool> visited(V, false);
    int count = 0;
    
    for(int i = 0; i < V; ++i){
        if(!visited[i]){
            traverse(adj, visited, i);
            count++;
        }
    }

    return count;
}