#include <iostream>
#include <vector>
#include <stack>
using namespace std;

//Leetcode 84: LARGEST RECTANGLE IN HISTOGRAM

//for every subarray, check the area of the rectangle formed via smallest in that (subarray * length of subarr)
//O(N^2), O(1) TLE
int LargestRectangleArea(vector<int>& heights) {
    int n = heights.size();
    int max_area = -1;
    for(int i = 0; i<n; ++i){
        int minheight = heights[i];
        int area = minheight;
        for(int j = i; j < n; ++j){ 
            minheight = min(minheight, heights[j]);
            area = minheight * (j-i+1);
            //cout<< i<<" "<<j<<" "<<minheight<<" "<<area<<endl;
            max_area = max(area, max_area);
        }
    }
    return max_area;
}

//Assume the current rectangle's height is the height of the largest rectangle, check how far it can stretch, ie between the first smaller height on both sides
//O(3*N), O(4*N) ie O(N), O(N)
vector<int> nxtsmaller(vector<int>& heights){
    int n = heights.size();
    vector<int> v(n, n);
    stack<int> s;
    for(int i = 0; i<n; ++i){
        while(!s.empty() && heights[s.top()]>heights[i]){
            v[s.top()] = i; s.pop();
        }
        s.push(i);
    }
    return v;
}
vector<int> lastsmaller(vector<int>& heights){
    int n = heights.size();
    vector<int> v(n, -1);
    stack<int> s;
    for(int i = n-1; i>=0; --i){
        while(!s.empty() && heights[s.top()]> heights[i]){
            v[s.top()] = i; s.pop();
        }
        s.push(i);
    }
    return v;
}
int largest_rectangle_area(vector<int>& heights){
    int n = heights.size();
    int max_area = -1;
    vector<int> nxt = nxtsmaller(heights);
    vector<int> last = lastsmaller(heights);
    for(int i = 0; i < n; ++i){
        int currHeight = heights[i];
        int currArea = currHeight * (nxt[i] - last[i] -1);
        //cout<<i<<" "<<nxt[i]<<" "<<last[i]<<" "<<currArea<<endl;
        max_area = max(max_area, currArea);
    }   
    return max_area;
}

//O(N), O(N), ONE PASS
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

//could've avoided the second loop by appending a 0 to heights, that way, every height would have a next smaller

int main(){
    vector<int> h = {2,4};
    cout<<LargestRectangleArea(h);
    return 0;
}