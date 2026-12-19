#include<algorithm>
#include<vector>
using namespace std;

//Leetcode 2088. Count fertile Pyramids in a Land

class Solution {    //O(m*n), O(m*n)
public:
    // return number of valid rows of a pyramid starting from r,c
    int validRows(int r, int c, int rI, vector<vector<int>>& memo,
                  const vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        if (r >= m || c < 0 || r < 0 || c >= n || grid[r][c] == 0)
            return 0;

        if (memo[r][c] != -1)
            return memo[r][c];
            
        int e = validRows(r + rI, c - 1, rI, memo, grid);
        int f = validRows(r + rI, c, rI, memo, grid);
        int g = validRows(r + rI, c + 1, rI, memo, grid);

        return memo[r][c] = min({e,f,g}) + 1;
    }

    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> memo(m, vector<int>(n, -1));
        vector<vector<int>> memoI(m, vector<int>(n, -1));
        int numPyramids = 0;
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                numPyramids += max(0, validRows(r, c, 1, memo, grid) - 1);
                numPyramids += max(0, validRows(r, c, -1, memoI, grid) - 1);
            }
        }
        return numPyramids;
    }
};


class SolutionTab{      //O(m*n), O(n)
public:
    int countPyramids(vector<vector<int>>& grid) {
        int n = grid[0].size();
        int m = grid.size();

        int totalPyramids = 0;
        vector<int> prev = grid.back(); // last row
        for (int r = m - 2; r >= 0; --r) {
            vector<int> curr = grid[r];
            for (int c = 1; c < n - 1; ++c) {
                if (grid[r][c] == 1) {
                    curr[c] = min({prev[c - 1], prev[c], prev[c + 1]}) + 1;
                    totalPyramids += curr[c] - 1;
                }
            }
            prev = move(curr);
        }

        prev = grid[0];
        for (int r = 1; r < m; ++r) {
            vector<int> curr = grid[r];
            for (int c = 1; c < n - 1; ++c) {
                if (grid[r][c] == 1) {
                    curr[c] = min({prev[c - 1], prev[c], prev[c + 1]}) + 1;
                    totalPyramids += curr[c] - 1;
                }
            }
            prev = move(curr);
        }

        return totalPyramids;
    }
};