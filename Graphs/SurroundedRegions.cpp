#include<vector>
using namespace std;

//Leetcode 130. Surrounded Regions

//Find regions having at least one 'O' at a boundary
class Solution {    //O(), O()
private:
    void capture(vector<vector<char>>& board, int row, int col, vector<pair<int, int>>& dirs){
        int m = board.size();
        int n = board[0].size();
        if(row < 0 || col < 0 || row >= m || col >= n || board[row][col] != 'O'){
            return;
        }

        board[row][col] = 'C';

        for(auto& dir: dirs){
            int r = row + dir.first;
            int c = col + dir.second;
            capture(board, r, c, dirs);
        }
    }
public:
    void solve(vector<vector<char>>& board) {
        int m = board.size();
        int n = board[0].size();
        vector<pair<int, int>> captured;
        vector<pair<int, int>> dirs = {{1,0}, {-1,0}, {0,1}, {0,-1}};
        for(int r = 0; r < m; ++r){
            if(board[r][0] == 'O'){
                capture(board, r, 0, dirs);
            }
            if(board[r][n-1] == 'O'){
                capture(board, r, n-1, dirs);
            }
        }
        for(int c = 1; c < n-1; ++c){
            if(board[0][c] == 'O'){
                capture(board, 0, c, dirs);
            }
            if(board[m-1][c] == 'O'){
                capture(board, m-1, c, dirs);
            }
        }

        for(int r = 0; r < m; ++r){
            for(int c = 0; c < n; ++c){
                if(board[r][c] == 'C') board[r][c] = 'O';
                else board[r][c] = 'X';
            }
        }
    }
};