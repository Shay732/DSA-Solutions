#include<algorithm>
#include<queue>
#include<vector>
using namespace std;

//Leetcode 743. Network Delay Time

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {

        vector<vector<pair<int, int>>> adj(n + 1);
        for(auto& time: times){
            adj[time[0]].push_back({time[1], time[2]});
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        vector<int> minTime(n + 1, 1e6);

        minTime[k] = 0;
        minHeap.push({0, k});
        
        while(!minHeap.empty()){
            auto[currTime, currNode] = minHeap.top();
            minHeap.pop();

            if(currTime > minTime[currNode]) continue;

            for(auto& edge: adj[currNode]){
                auto [nextNode, nextTime] = edge;
                int nextTotalTime = nextTime + currTime;
                if(minTime[nextNode] > nextTotalTime){
                    minTime[nextNode] = nextTotalTime;
                    minHeap.push({nextTotalTime, nextNode});
                }
            }
        }

        int mintime = *max_element(minTime.begin() + 1, minTime.end());
        return mintime == 1e6? -1: mintime;
    }
};