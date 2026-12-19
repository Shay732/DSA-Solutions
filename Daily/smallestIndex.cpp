#include<vector>
#include<iostream>
using namespace std;

//Leetcode 3550. Smallest Index With Digit Sum Equal to Index

//O(n), O(1)

int sumOfDigits(int n){
    int sum = 0;
    while(n){
        sum += n%10;
        n /= 10;
    }
    return sum;
}

int smallestIndex(vector<int>& nums) {
    int n = nums.size();
    for(int i = 0; i < n; ++i){
        if(i == sumOfDigits(nums[i])) return i;
    }
    return -1;
}


int main(){
    cout<<sumOfDigits(13401);
    return 0;
}