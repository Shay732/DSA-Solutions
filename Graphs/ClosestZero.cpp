#include<queue>
#include<iostream>
#include <vector>
#include<algorithm>
using namespace std;

// Leetcode 542. 01 Matrix

// return the closest zero to mat[r][c]
class Solution {    //O(m*n), O(1)
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        int MAX_DIST = m * n;

        for(int r = 0; r < m; ++r){ //check top and left
            for(int c = 0; c < n; ++c){
                if(mat[r][c] == 0){
                    continue;
                }

                mat[r][c] = MAX_DIST;

                if(r > 0) mat[r][c] = min(mat[r][c], 1 + mat[r-1][c]);
                if(c > 0) mat[r][c] = min(mat[r][c], 1 + mat[r][c-1]);
            }
        }

        for(int r = m-1; r >= 0; --r){  //check bottom and right
            for(int c = n-1; c >= 0; --c){
                if(mat[r][c] == 0){
                    continue;
                }

                if(r < m-1) mat[r][c] = min(mat[r][c], 1 + mat[r+1][c]);
                if(c < n-1) mat[r][c] = min(mat[r][c], 1 + mat[r][c+1]);
            }
        }
        return mat;
    }
};

class SolutionBFS{     //O(m*n), O(m*n)
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat){
        int m = mat.size();
        int n = mat[0].size();
        
        vector<vector<int>> ans(m, vector<int>(n, -1));
        queue<pair<int, int>> q;

        for(int r = 0; r < m; ++r){
            for(int c = 0; c < n; ++c){
                if(mat[r][c] == 0){
                    ans[r][c] = mat[r][c];
                    q.push({r, c});
                }
            }
        }
        //-1 on ans means unvisited, 0 means 0 distance from closest 0
        //queue has all the zeroes

        int dirs[4][2] = {{1,0}, {-1,0}, {0, -1}, {0, 1}};
        int distance = 0;   //distance of current queue cells from closest 0
        while(!q.empty()){
            int levelSize = q.size();
            for(int i = 0; i < levelSize; ++i){ 
                int r = q.front().first;
                int c = q.front().second;
                q.pop();
                for(auto& dir: dirs){
                    int row = r + dir[0];
                    int col = c + dir[1];
                    bool inBounds = row < m && col < n && row >= 0 && col >= 0;
                    bool unVisited = inBounds? ans[row][col] == -1: false;
                    if(unVisited){
                        ans[row][col] = distance + 1;
                        q.push({row, col});
                    }
                }
            }
            distance++;
        }
        return ans;    
    }
};

int main(){
    vector<vector<int>> mat = {
        {0, 0, 0},
        {0, 1, 0},
        {1, 1, 1}
    };

    Solution sol;
    vector<vector<int>> m = sol.updateMatrix(mat);
    int mm = mat.size();
    int n = mat[0].size();
    for (int r = 0; r < mm; ++r) {
        for (int c = 0; c < n; ++c) {
            cout<<m[r][c]<<"  ";
        }
        cout<<endl;
    }

    return 0;
}