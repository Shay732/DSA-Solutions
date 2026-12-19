#include<queue>
#include<vector>
using namespace std;

//Leetcode 1334. Find the City With the Smallest Number of Neighbors at a Threshold Distance

class Solution1 {    //Floyd Warshall
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<int>> dist(n, vector<int>(n, 1e9));

        for(int i = 0; i < n; ++i){
            dist[i][i] = 0;
        }

        for(auto& edge: edges){
            dist[edge[0]][edge[1]] = edge[2];
            dist[edge[1]][edge[0]] = edge[1];
        }

        for(int transit = 0; transit < n; ++transit){
            for(int r = 0; r < n; ++r){
                for(int c = 0; c < n; ++c){
                    dist[r][c] = min(dist[r][c], dist[r][transit] + dist[transit][c]);
                }
            }
        }

        int ans = -1;
        int minCities = 1e9;
        for(int r = 0; r < n; ++r){
            int currCities = 0;
            for(int c = 0; c < n; ++c){
                if(dist[r][c] <= distanceThreshold){
                    currCities++;
                }
            }
            if(currCities <= minCities){
                minCities = currCities;
                ans = r;
            }
        }

        return ans;
    }
};

class Solution{         //Dijkstra on evry node
private:
    vector<int> DijksDist(int start, vector<vector<pair<int, int>>>& adj){
        int n = adj.size();
        vector<int> dist(n, 1e9);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        
        pq.push({0, start});
        dist[start] = 0;

        while(!pq.empty()){
            int u = pq.top().second;
            int currDist = pq.top().first;
            pq.pop();

            for(auto& edge: adj[u]){
                int v = edge.second; int w = edge.first;
                if(dist[v] > currDist + w){
                    dist[v] = currDist + w;
                    pq.push({dist[v], v});
                }
            }
        }
        return dist;
    }
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold){
        vector<vector<pair<int, int>>> adj(n);      //weight, node
        for(auto& edge: edges){
            adj[edge[0]].push_back({edge[2], edge[1]});
            adj[edge[1]].push_back({edge[2], edge[0]});
        }

        vector<vector<int>> adjMat(n, vector<int>(n, 1e9));
        for(int i = 0; i < n; ++i){
            adjMat[i] = DijksDist(i, adj);
        }

        int ans = -1;
        int minCities = 1e9;
        for(int r = 0; r < n; ++r){
            int currCities = 0;
            for(int c = 0; c < n; ++c){
                if(adjMat[r][c] <= distanceThreshold){
                    currCities++;
                }
            }
            if(currCities <= minCities){
                minCities = currCities;
                ans = r;
            }
        }
        return ans;
    }
};