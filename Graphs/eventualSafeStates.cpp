#include<queue>
#include<vector>
#include<unordered_map>
using namespace std;

//Leetcode 802. Find Eventual Safe State

//A node is safe if it is not a part of a cycle(it cannot reach a cycle)
// A node is safe if it is not a part of a cycle(it cannot reach a cycle)
class Solution {
private:
    bool cycle(int node, vector<int>& state, vector<vector<int>>& graph) {
        if (node >= graph.size()) {
            return false;
        }

        if (state[node] == 2)
            return false;
        if (state[node] == 1)
            return true;

        state[node] = 1;
        for (int nextNode : graph[node]) {
            if (cycle(nextNode, state, graph)) {
                return true;
            }
        }
        state[node] = 2;
        return false;
    }

public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> state(n, 0);
        vector<int> safe;
        for (int node = 0; node < n; ++node) {
            if (cycle(node, state, graph) == false) {
                safe.push_back(node);
            }
        }
        return safe;
    }
};