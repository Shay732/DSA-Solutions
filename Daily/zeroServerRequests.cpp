#include<vector>
using namespace std;

//Leetcode 2747. Count Zero Request Servers

class SolutionA {   //O(q * (n + l)), O(n)    
public:
    vector<int> countServers(int n, vector<vector<int>>& logs, int x,
                             vector<int>& queries) {
        vector<int> arr((int)queries.size(), n);

        int q = queries.size();
        for (int i = 0; i < q; ++i) {
            int query = queries[i];
            int start = query - x;
            int end = query;
            vector<bool> found(n + 1, false);
            for (vector<int>& log : logs) {
                if (!found[log[0]] && log[1] >= start && log[1] <= end) {
                    found[log[0]] = true;
                    arr[i]--;
                }
            }
        }

        return arr;
    }
};

class Solution{
public:

}