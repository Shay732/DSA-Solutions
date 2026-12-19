#include<queue>
#include<vector>
#include<algorithm>
#include<tuple>
using namespace std;

//Leetcode 1631. Path With Minimum Effort

class SolutionBinarySearch {    //O(n * m * log(max H)), O(m * n)        Binary Search on limits of maxEffort, BFS
private:
    //return true if can reach last cell using the current limit for maxEffort
    bool canReach(int limit, vector<vector<int>>& heights){
        int m = heights.size();
        int n = heights[0].size();

        vector<vector<bool>> visited(m, vector<bool>(n, false));
        queue<pair<int, int>> q;
        q.push({0, 0});
        visited[0][0] = true;
        const int dirs[4][2] = {{1,0}, {-1,0}, {0,1}, {0, -1}};

        while(!q.empty()){
            int r = q.front().first;
            int c = q.front().second;
            q.pop();

            if(r == m-1 && c == n-1) return true;

            for(auto& dir: dirs){
                int nr = r + dir[0];
                int nc = c + dir[1];
                if(nr < m && nc < n && nr >=0 && nc >= 0 && !visited[nr][nc] && abs(heights[r][c] - heights[nr][nc]) <= limit){
                    q.push({nr, nc});
                    visited[nr][nc] = true;
                }
            }
        }
        return false;
    }

public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int low = 0, high = 1e6;
        while(low < high){
            int mid = (high + low)/2;
            if(canReach(mid, heights)){
                high = mid;
            }
            else{
                low = mid + 1;
            }
        }
        return low;
    }
};

class Solution{    //O(m*n*log(m*n)), O(m*n)   Dijkstra
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int m = heights.size();
        int n = heights[0].size(); 

        const int dirs[4][2] = {{1,0}, {-1,0}, {0, 1}, {0,-1}};
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        vector<vector<int>> minCost(m, vector<int>(n, 1e9));    //stores tentative minimum max effort for reaching a cell
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> minHeap;      //{cost, row, col}
        
        minHeap.push({0,0,0});
        minCost[0][0] = 0;


        while(!minHeap.empty()){
            auto[e, r, c] = minHeap.top();
            minHeap.pop();

            if(r == m-1 && c == n-1) return e;
            if(visited[r][c]) continue;
            visited[r][c] = true;

            for(auto& dir: dirs){
                int nr = r + dir[0];
                int nc = c + dir[1];
                if(nr >= m || nc >= n || nr < 0 || nc < 0 || visited[nr][nc]) continue;
                int currEffort = abs(heights[r][c] - heights[nr][nc]);
                int effort = max(currEffort, e);
                if(effort < minCost[nr][nc]){
                    minHeap.push({effort, nr, nc});
                    minCost[nr][nc] = effort;
                }
            }
        }

        return minCost[m-1][n-1];
    }
};

