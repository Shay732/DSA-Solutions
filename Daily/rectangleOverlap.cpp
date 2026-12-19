#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

//Leetcode 836: Rectangle Overlap
//O(1), O(1)
bool isRectangleOverlap(vector<int>& rec1, vector<int>& rec2) {
    int greaterleft = max(rec1[0], rec2[0]);
    int greaterbottom = max(rec1[1], rec2[1]);
    int lowertop = min(rec1[3], rec2[3]);
    int lowerright = min(rec1[2], rec2[2]);

    return (lowertop > greaterbottom && lowerright > greaterleft);
}

//can also check: left end of both rectangles should be lower than the right of the other rectangle
//bottom of both rectangles should be lower than the top of the other rectangle
bool isrectOverlap(vector<int>& rec1, vector<int>& rec2){
    bool xOverlap = rec1[0] < rec2[2] && rec2[0] < rec1[2];
    bool yOverlap = rec1[1] < rec2[3] && rec2[1] < rec1[3];
    return xOverlap && yOverlap;
}


int main(){
    vector<int> r1= {0,0,1,1};
    vector<int> r2 = {2,2,3,3};
    cout<<isRectangleOverlap(r1,r2);
}