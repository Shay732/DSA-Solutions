//#include "largestRectangle.h"
#include <iostream>
#include <vector>
#include <stack>
using namespace std;

//Leetcode 85: MAXIMAL RECTANGLE
    // starting from the bottom row, we need to find the maximum area rectangle
    // formed by different heights where height of each index(with value 1)
    // within the row is the number of consecutive 1s starting from that row

//O(N^2 * M), O(M)
int MaximalRectangle(vector<vector<char>>& matrix) {
    int n = matrix.size();
    int m = matrix[0].size();
    int maxarea = 0;
    for (int row = n - 1; row >= 0; row--) {
        vector<int> heights;
        for (int column = 0; column < m; ++column) {
            if (matrix[row][column] == '1') {
                int height = 1;
                int r = row - 1;
                while (r >= 0 && matrix[r][column] == '1') {
                    height++;
                    r--;
                }
                heights.push_back(height);
            } else {
                heights.push_back(0);
            }
        }
        int area = largestRectangleArea(heights);
        maxarea = max(maxarea, area);
    }
    return maxarea;
}

//O(N*M), O(M)      start at the top and increment height for each new row
int maximalRectangle(vector<vector<char>>& matrix){
    int n = matrix.size();
    int m = matrix[0].size();
    int maxarea = 0;
    //int height = 0;
    vector<int> heights(m, 0);
    for(int row = 0; row < n; row++){
        for(int column = 0; column < m; ++column){
            if(matrix[row][column] == '1'){
                heights[column]++;
            }
            else{
                heights[column] = 0;
            }
        }
        int area = largestRectangleArea(heights);
        maxarea = max(maxarea, area);
    }
    return maxarea;
}

//Helper
int largestRectangleArea(vector<int>& heights) {
    stack<int> s;
    int maxarea = -1;
    int n = heights.size();
    for (int i = 0; i < n; ++i) {
        while (!s.empty() && heights[s.top()] > heights[i]) {
            int currheight = heights[s.top()];
            s.pop();
            int left = s.empty()? -1: s.top();
            int currarea = currheight * (i - left - 1);
            // cout<<i<<" "<<s.top()<<" "<<currarea<<endl;
            maxarea = max(maxarea, currarea);
        }
        s.push(i);
    }
    while (!s.empty()) {
        int currheight = heights[s.top()];
        s.pop();
        int left = s.empty() ? -1 : s.top();
        int currarea = currheight * (n - left - 1);
        maxarea = max(currarea, maxarea);
        // cout<<n<<" "<<left<<" "<<currarea<<endl;
    }
    return maxarea;
}

int main(){
    vector<vector<char>> matrix = {
    {'1', '0', '1', '0', '0'},
    {'1', '0', '1', '1', '1'},
    {'1', '1', '1', '1', '1'},
    {'1', '0', '0', '1', '0'}
};
    cout<<maximalRectangle(matrix);
    return 0;
}