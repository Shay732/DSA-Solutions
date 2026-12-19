#include<vector>
using namespace std;

//Leetcode 1992. Find All Groups of Farmland

class Solution { // O(n*m), O(1)
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();

        vector<vector<int>> farmLand;
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (land[r][c] == 1 && (r == 0 || land[r - 1][c] == 0) &&
                    (c == 0 || land[r][c - 1] == 0)) {
                    int nc = c + 1;
                    while (nc < n && land[r][nc] == 1)
                        nc++;
                    int nr = r + 1;
                    while (nr < m && land[nr][c] == 1)
                        nr++;
                    
                    farmLand.push_back({r, c, nr - 1, nc - 1});
                    c = nc;
                }
            }
        }

        return farmLand;
    }
};