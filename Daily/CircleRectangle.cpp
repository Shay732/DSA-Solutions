#include<iostream>
#include<vector>
#include<cmath>
#include <complex>
using namespace std;


//Leetcode 1401. Circle and Rectangle Overlapping
//maximum intersection happens along the line joining their centres
//distance between centres should be less than (r+a) where a is the distance of the point on the rectangle along the line joining their centres.

bool CheckOverlap(int radius, int xCenter, int yCenter, int x1, int y1, int x2, int y2) {
    float sqCenterX = x1/2.0 + x2/2.0;
    float sqCenterY = y1/2.0 + y2/2.0;
    float distCenters = hypot((yCenter - sqCenterY), (xCenter - sqCenterX));
    //cout<<distCenters<<endl;

    //line joining their centres: y-sCy = (sCy - yC)/(sCx - xC) * (x - sCx)
    float diagSlope = (y2-y1)/(x2-x1);
    float m = (sqCenterY - yCenter) / (sqCenterX - xCenter);
    cout<<"M "<<m<<" diag "<<diagSlope<<endl;
    //(a1,b1) is one of the points of intersection of line joining centres and rectangle
    //we can take any of the two intersections since we are interested in the distance which is the same for both
    float a1 = 0, b1 = 0;
    if (abs(diagSlope) == abs(m)){
        a1 = x1; b1 = y1; 
    }
    else if(abs(diagSlope) > abs(m)){     //the line joining centres intersects rectangle on the vertical sides
        a1 = x2;
        b1 = m * (a1 - sqCenterX) + sqCenterY;
    }
    else if(abs(diagSlope) < abs(m)){
        b1 = y1;  //or b1 = y2;
        a1 = (b1 - sqCenterY) / m + sqCenterX;
    }

    float sqDist = hypot((b1 - sqCenterY), (a1 - sqCenterX));
    //cout<<sqDist<<" "<<distCenters<<endl;
    return (sqDist + radius) >= distCenters;
}



// Find the point on(or inside the rectangle) closest to the centre of the circle
//
bool checkOverlap(int radius, int xCenter, int yCenter, int x1, int y1,
                    int x2, int y2) {
                    

                    
                    
}

int main(){
    cout<<checkOverlap(1, 1, 1,-3,-3,3,3);
    cout<<endl;
    cout<<checkOverlap(1,0,0,1, -1,3,1);
}