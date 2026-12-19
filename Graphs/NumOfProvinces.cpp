#include"disjoint_set.h"
#include<vector>
using namespace std;

//Leetcode 547. Number of Provinces

//Approach 1: Convert AdjMatrix to AdjList (O(V^2) space)
class SolutionAdjList{
private:
    //O(v^2), O(v+e)
    vector<vector<int>> adjList(const vector<vector<int>>& adjMatrix){
        int v = adjMatrix.size();
        vector<vector<int>> adj(v);

        for(int i = 0; i < v; ++i){
            for(int j = 0; j < v; ++j){
                if(adjMatrix[i][j] == 1){
                    adj[i].push_back(j);
                }
            }
        }

        return adj;
    }

    //O(v + e), O(v)
    void traverse(const vector<vector<int>>& adj, vector<bool>& visited, int node){
        visited[node] = true;
        for(int neighbour: adj[node]){
            if(!visited[neighbour]){
                traverse(adj, visited, neighbour);
            }
        }
    }

    //O(v + e), O(v)
    int findNumberOfComponent(int V, const vector<vector<int>> &adj) {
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

public:
    //O(v^2), O(v+e)
    int findCircleNum(vector<vector<int>>& isConnected) {
        int v = isConnected.size();
        vector<vector<int>> adj = adjList(isConnected);
        return findNumberOfComponent(v, adj);
    }

};


//Approach 2:Direcly from Adj Matrix O(V) space
class Solution{
    //O(v^2), O(v)
    void traverse(const vector<vector<int>>& adjMatrix, vector<bool>& visited, int node){
        visited[node] = true;
        for(int i = 0 ; i < adjMatrix.size(); ++i){
            if(adjMatrix[node][i] == 1 && !visited[i]){
                traverse(adjMatrix, visited, i);
            }
        }
    }
public:
    //O(v^2), O(v)
    int findCircleNum(vector<vector<int>>& isConnected){
        int v = isConnected.size();
        vector<bool> visited(v, false);
        int count = 0;

        for(int i = 0; i < v; ++i){
            if(!visited[i]){
                traverse(isConnected, visited, i);
                count++;
            }
        }

        return count;
    }
};

//Using Disjoint set
class Solution1{    //O(V^2 * α(V)), O(V)
public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        int V = isConnected.size();
        disjoint_set ds(V);     //O(V), O(V)

        for(int u = 0; u < V; ++u){        //O(V^2), O(α(V))
            for(int v = u + 1; v < V; ++v){
                if(isConnected[u][v]){
                    ds.union_rank(u, v);
                }
            }
        }

        int count = 0;
        for(int i =0; i < V; ++i){      //O(V * α(V))
            if(ds.ult_parent(i) == i){
                count++;
            }
        }

        return count;
    }
};