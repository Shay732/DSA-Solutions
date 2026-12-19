#include<algorithm>
#include<vector>
using namespace std;

//Leetcode 435. Non-overlapping Intervals

//if two intervals overlap, the first of them(sorted by end time) is guaranteed to not overlap with the previous interval, 
//the second of them may or may not overlap with the previous of the first. 
//in any case, removing the greater end time is better since even if it does NOT overlap with the interval that came before the first of the two, 
//it still extends further ahead of the first!

int EraseOverlapIntervals(vector<vector<int>>& intervals){
    int count = 0;
    int n = intervals.size();
    sort(intervals.begin(), intervals.end());
    for(int i = 0; i < n-1; ++i){
        if(intervals[i][1] > intervals[i+1][0]){
                if(intervals[i+1][1] > intervals[i][1]){
                vector<int> temp = intervals[i+1];
                intervals[i+1] = intervals[i];
                intervals[i] = temp;
            }
            count++;
        }
    }
    return count;
}

//sort by end time
//O(nlogn), O(1)
int eraseOverlapIntervals(vector<vector<int>>& intervals){
    int count = 0;
    int n = intervals.size();
    sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b){
        return a[1] < b[1];
    });
    int end = intervals[0][1];

    for(int i = 1; i < n; ++i){
        if(intervals[i][0] < end){
            count++;
        }
        else{
            end = intervals[i][1];
        }
    }

    return count;
}

//we can also go in reverse(sort based on start time) and remove the one with earlier start time in case of two overlapping intervals
//similarly in reverse(sorted in order of start time), for a pair of overlapping intervals, first is the larger start, 
//second is smaller start. first is guaranteed to not overlap with intervals starting after it, second may or may not, 
//but since it starts earlier, we remove it. Question, will this algorithm always end up removing the same intervals as the other(end time)

//This will also give the optimal answer but the intervals removed might vary from earlier
int eraseoverlapIntervals(vector<vector<int>>& intervals){
    sort(intervals.begin(), intervals.end());
    int n = intervals.size();
    int lastStart = intervals[n-1][0];
    int count = 0;
    for(int i = n-2; i >= 0; --i){
        if(intervals[i][1] > lastStart){
            count++;
        }
        else{
            lastStart = intervals[i][0];
        }
    }
    return count;
}