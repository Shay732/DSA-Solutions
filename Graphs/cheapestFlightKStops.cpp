#include<climits>
#include<iostream>
#include<queue>
#include<vector>
using namespace std;

//BFS only for up to k levels or until reach destination
class SolutionBFS {            //O(e * k), O(n + e)
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int, int>>> adj(n);  //adj[from] = [to, price]

        for(vector<int>& flight: flights){
            adj[flight[0]].push_back({flight[1], flight[2]});
        }

        vector<int> minPrice(n, INT_MAX);
        queue<pair<int, int>> q;       //stop, price upto src
        
        minPrice[src] = 0;
        q.push({src, 0});

        int stops = 0;
        while(!q.empty() && stops <= k){
            int levelSize = q.size();

            for(int i = 0; i < levelSize; ++i){
                int currStop = q.front().first;
                int currTotalPrice = q.front().second;
                q.pop();

                for(auto& next: adj[currStop]){
                    int nextStop = next.first;
                    int nextPrice = next.second;
                    if(minPrice[nextStop] > nextPrice){
                        int nextTotalPrice = currTotalPrice + nextPrice; 
                        minPrice[nextStop] = nextTotalPrice;
                        q.push({nextStop, nextTotalPrice});
                    }
                }
            }
            stops++;
        }
        return minPrice[dst] == INT_MAX? -1: minPrice[dst];
    }
};

class Solution {            //O(k * e), O(n)
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst,
                          int k) {
        vector<int> prev(n, INT_MAX);
        prev[src] = 0;

        for (int i = 0; i <= k; ++i) {
            vector<int> curr = prev;
            bool modified = false;
            for (auto& flight : flights) {
                int u = flight[0], v = flight[1], w = flight[2];
                if (prev[u] != INT_MAX) {
                    if (curr[v] > prev[u] + w) {
                        curr[v] = prev[u] + w;
                        modified = true;
                    }
                }
            }
            if (!modified)
                break;
            prev = move(curr);
        }

        return prev[dst] == INT_MAX? -1: prev[dst];
    }
};

int main(){
    int n = 4;
    vector<vector<int>> flights = {{0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}};
    int src = 0;
    int dst = 3;
    int k = 1;
    Solution sol;
    cout<<sol.findCheapestPrice(n, flights, src, dst, k);
}