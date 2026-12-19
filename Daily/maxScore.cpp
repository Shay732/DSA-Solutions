#include<iostream>
#include<vector>
#include <climits>
#include<algorithm>
using namespace std;

//Leetcode 1423: Maximum Points You Can Obtain from Cards
//O(n), O(1)
int maxScore(vector<int>& cardPoints, int k) {
    int n = cardPoints.size();
    int totalSum = 0;
    for (int point : cardPoints) {
        totalSum += point;
    }
    if(n==k) return totalSum;
    // Now we subract the sum of the subarray with minimum sum and length of
    // subarray = n-k ie a sliding window of length n-k
    int length = 0;
    int left = 0;
    int currPoints = 0;
    int minPoints = INT_MAX;
    for (int right = 0; right < n; ++right) {
        currPoints += cardPoints[right];
        length++;

        if (length == n - k) {
            minPoints = min(minPoints, currPoints);
            currPoints -= cardPoints[left];
            length--;
            left++;
        }
    }
    return totalSum - minPoints;
}

//O(k), O(1)
//All possible ways to take the numbers
//Start with taking k cards from left side
//Remove the last taken card, take the other choice(n-1-i) that could've been taken in its place
int maxscore(vector<int>& cardPoints, int k) {
    int n = cardPoints.size();
    int currPoints = 0;
    for (int i = 0; i < k; ++i) {
        currPoints += cardPoints[i];
    }

    int maxPoints = currPoints;
    for (int i = 0; i < k; ++i) {
        currPoints -= cardPoints[k - 1 - i];
        currPoints += cardPoints[n - 1 - i];
        maxPoints = max(maxPoints, currPoints);
    }
    return maxPoints;
}

int main(){
    vector<int> c = {1,2,3,4,5,6,1};
    cout<<maxscore(c, 3);
    return 0;
}