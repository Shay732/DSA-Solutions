#include <iostream>
using namespace std;


//Leetcode 278. First Bad Version
//O(logN), O(1)
int firstBadVersion(int n) {
    int low = 1, high = n;
    while(low <= high){
        int mid = low + (high-low)/2;
        if(isBadVersion(mid)){      //isBadVersion is predefined in the given problem in Leetcode
            high = mid - 1;
        }
        else{
            low = mid + 1;
        }
    }
    return low;
}