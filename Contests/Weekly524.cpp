#include<algorithm>
#include<iostream>
#include<vector>
using namespace std;

//Weekly Contest 524

int minDeletions(vector<int>& nums){
    int n = nums.size();
    int count = 0;
    for(int i = 0; i < n-1; ++i){
        if(nums[i] == nums[i + 1]){
            count++;
        }
    }
    return count;
}

vector<int> lastVisitedCell(vector<vector<char>>& grid) {
    int m = grid.size(), n = grid[0].size();

    int row = 0; int col = 0;
    int lvr = 0; int lvc = 0;

    while((row >= 0 && row < m) && (col >=0 && col < n) && grid[row][col] != 'X'){
        lvr = row;
        lvc = col;
        char cell = grid[row][col];
        if(cell == 'L'){
            col--;
        }
        else if(cell == 'R'){
            col++;
        }
        else if(cell == 'U'){
            row--;
        }
        else if(cell == 'D'){
            row++;
        }
        grid[lvr][lvc] = 'X';
    }
    return {lvr, lvc};
}

// int findColoredRoot(vector<vector<int>>& edges, string colors) {
   
// }

vector<vector<int>> rmOverlap(vector<vector<int>>& intervals){
    sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b){
        return a[1] < b[1];
    });

    vector<vector<int>> res;
    int count = 0;
    int n = intervals.size();
    for(int i = 0; i < n-1; ++i){
        if()
    }
}

vector<vector<int>> mI(vector<vector<int>>& intervals){
    //sort by end time
    sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b){
        return a[1] < b[1];
    });

    vector<vector<int>> res;
    int n = intervals.size();
    int st = intervals[0][0];
    int end = intervals[0][1];
    for(int i = 0; i < n-1; ++i){
        //if ends before the next starts, add the whole interval        
        if(end < intervals[i+1][0]){
            res.push_back({st, end});
            st = intervals[i+1][0];
            end = intervals[i+1][1];
        }
        
        //if starts before the next start and ends before the next end st = intervals[i][0]
        else if(st <= intervals[i+1][0] && end <= intervals[i+1][1]){
            end = intervals[i+1][1];
        }

        //if next starts before this start
        else if(st >= intervals[i+1][0]){
            st = intervals[i+1][0];
            end = intervals[i+1][1];
        }

    }
    res.push_back({st, end});
    return res;
}
vector<vector<int>> mergeIntervals(vector<vector<int>>& intervals){
    vector<vector<int>> res = mI(intervals);
    vector<vector<int>> m = mI(res);
    while(res.size() > m.size()){
        res = m;
        m = mI(m);
    }
    return res;
}

// int minSelection(vector<vector<int>>& availableIntervals, vector<vector<int>>& targetIntervals) {

// }


int main(){
    vector<vector<int>> a = {{1,3}, {2,5}, {3,5}, {6,99}, {11,15}, {12, 13}, {7,8}, {9,14}, {10,11}, {10,13}};
    vector<vector<int>> m = mergeIntervals(a);
    m = mergeIntervals(m);
    m = mergeIntervals(m);
    for(vector<int> v: m){
        for(int a: v){
            cout<<a<<" ";
        }
        cout<<endl;
    }

}