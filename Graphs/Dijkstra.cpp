#include<unordered_map>
#include<vector>
#include<queue>
using namespace std;

class Solution {
public:
    unordered_map<int, int> shortestPath(int n, vector<vector<int>>& edges, int src) {
        vector<vector<pair<int, int>>> adj(n);
        for(vector<int>& edge: edges){
            int a = edge[0];
            int b = edge[1];
            int w = edge[2];

            adj[a].push_back({b, w});
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;        //dist, ind
        vector<bool> visited(n, false);
        vector<int> minDist(n, 1e9);

        minDist[src] = 0;
        minHeap.push({0, src});

        while(!minHeap.empty()){
            int dist = minHeap.top().first;
            int node = minHeap.top().second;
            
            minHeap.pop();
            if(visited[node]) continue;
            visited[node] = true;

            for(auto& it: adj[node]){       //for every edge from node
                int nextNode = it.first;
                int weight = it.second;
                int currDist = dist + weight;
                if(!visited[nextNode] && currDist < minDist[nextNode]){
                    minDist[nextNode] = currDist;
                    minHeap.push({currDist, nextNode});
                }
            }
        }

        unordered_map<int, int> result;
        result.reserve(n);
        for(int i = 0; i < n; ++i){
            result[i] = minDist[i] == 1e9? -1: minDist[i];
        }
        return result;
    }
};