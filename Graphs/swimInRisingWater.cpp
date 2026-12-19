#include<tuple>
#include<vector>
#include<queue>
using namespace std;

class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();

        vector<vector<bool>> visited(n, vector<bool>(n, false));
        vector<vector<int>> minTime(n, vector<int>(n, 1e9));
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
                       greater<tuple<int, int, int>>>
            minHeap; // minTime, r, c
        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        minTime[0][0] = grid[0][0];
        minHeap.push({grid[0][0], 0, 0});

        while (!minHeap.empty()) {
            auto [currTime, r, c] = minHeap.top();
            minHeap.pop();

            if (r == n - 1 && c == n - 1)
                return currTime;
            if (visited[r][c])
                continue;
            visited[r][c] = true;

            for (auto& dir : dirs) {
                int nr = r + dir[0];
                int nc = c + dir[1];
                if (nr < 0 || nc < 0 || nr >= n || nc >= n || visited[nr][nc])
                    continue;
                int nextElev = grid[nr][nc];
                int nextTime = max(nextElev, currTime);
                if (nextTime < minTime[nr][nc]) {
                    minTime[nr][nc] = nextTime;
                    minHeap.push({nextTime, nr, nc});
                }
            }
        }
        return minTime[n - 1][n - 1];
    }
};