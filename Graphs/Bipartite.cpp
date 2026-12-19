#include<iostream>
#include<queue>
#include<vector>
using namespace std;

//Leetcode 785. Is Graph Bipartite?

//Bipartite if: no cycles
//if cycles present but each cycle consists of an even number of elements
class Solution {
public:
    // use two colours(0,1), if you meet a visited(colour not -1) and colour of
    // that node is the same as the current node, it is an odd cycle
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> color(n, -1); //-1 means unvisited

        for (int node = 0; node < n; ++node) {
            if (color[node] != -1)
                continue;

            queue<int> q;
            q.push(node);
            color[node] = 0;

            while (!q.empty()) {
                int currNode = q.front();
                q.pop();

                for (int nextNode : graph[currNode]) {
                    if (color[nextNode] == -1) {
                        color[nextNode] = 1 - color[currNode];
                        q.push(nextNode);
                    } else if (color[nextNode] == color[currNode])
                        return false;
                }
            }
        }
        return true;
    }
};


int main(){
    Solution sol;
}