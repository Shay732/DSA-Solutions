#include<vector>
using namespace std;

//Leetcode 36. Valid Sudoku

class Solution {    //O(243), O(10)  {O(3 * n^2), O(n + 1) for nxn sudoku}
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        // row
        vector<bool> inRow(10, false);
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (board[r][c] == '.')
                    continue;
                int num = board[r][c] - '0';
                if (inRow[num]) {
                    return false;
                }
                inRow[num] = true;
            }
            fill(inRow.begin(), inRow.end(), false);
        }

        vector<bool> inCol(10, false);
        for (int c = 0; c < 9; ++c) {
            for (int r = 0; r < 9; ++r) {
                if (board[r][c] == '.')
                    continue;
                int num = board[r][c] - '0';

                if (inCol[num]) {
                    return false;
                }
                inCol[num] = true;
            }
            fill(inCol.begin(), inCol.end(), false);
        }

        vector<bool> inSubBox(10, false);
        for (int i = 0; i < 9; ++i) {
            int b = 3 * (i % 3), a = 3 * (i / 3);
            for (int r = a; r < a + 3; ++r) {
                for (int c = b; c < b + 3; ++c) {
                    if (board[r][c] == '.')
                        continue;
                    int num = board[r][c] - '0';

                    if (inSubBox[num]) {
                        return false;
                    }
                    inSubBox[num] = true;
                }
            }
            fill(inSubBox.begin(), inSubBox.end(), false);
        }

        return true;
    }
};