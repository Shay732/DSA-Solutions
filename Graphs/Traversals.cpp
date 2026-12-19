#include<iostream>
#include<queue>
#include<vector>
using namespace std;

//Traversals in a Graph
//0 indexed graphs with V nodes
//starting traversal from node 0

vector<vector<int>> adjacency_list(int V, vector<vector<int>>& edges){
    vector<vector<int>> adj(V);
    for(auto edge: edges){
        int u = edge[0];
        int v = edge[1];    
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    return adj;
}

void traverse(vector<vector<int>>& adj, vector<int>& dfs, vector<bool>& visited, int node){
    dfs.push_back(node);
    visited[node] = true;

    for(int neighbour: adj[node]){
        if(!visited[neighbour]){
            traverse(adj, dfs, visited, neighbour);
        }
    }
}
//O(V + E), O(V + E)
vector<int> dfsOfGraph(int V, vector<vector<int>>& edges) {
    vector<int> dfs;
    vector<bool> visited(V, false);
    vector<vector<int>> adj = adjacency_list(V, edges);
    traverse(adj, dfs, visited, 0);
    return dfs;
}

//O(V + E), O(V + E)
vector<int> bfsOfGraph(int V, vector<vector<int>>& edges) {
    queue<int> q;
    vector<bool> visited(V, false);
    vector<int> res;
    vector<vector<int>> adj = adjacency_list(V, edges);

    visited[0] = true;
    q.push(0);

    while(!q.empty()){
        int node = q.front();
        q.pop();

        res.push_back(node);

        for(int neighbour: adj[node]){
            if(!visited[neighbour]){
                visited[neighbour] = true;
                q.push(neighbour);
            }
        }
    }
    return res;
}

int main(){
    int v = 5;
    vector<vector<int>> edges = {{0,1}, {0,2}, {0,3}, {2,4}};
    vector<int> dfs = dfsOfGraph(v, edges);
    vector<int> bfs = bfsOfGraph(v, edges);
    for(int i: dfs) cout<<i<<" ";
    cout<<endl;
    for(int i: bfs) cout<<i<<" ";
    cout<<endl;
    return 0;
}