#include<algorithm>
#include<iostream>
#include<vector>
#include<string>
using namespace std;

//Leetcode 2409. Count Days Spent Together

//Find the day of arrival and leaving, 

int day(string s){
    vector<int> daysInMonth = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int month = (((s[0] - '0') * 10) + (s[1] - '0'));
    int date = (((s[3] - '0') * 10) + (s[4] - '0'));
    int days = date;
    for(int i = 0; i < month - 1; ++i){
        days += daysInMonth[i];
    }
    return days;
}

//O(1), O(1)
int countDaysTogether(string arriveAlice, string leaveAlice, string arriveBob, string leaveBob) {
    int aliceArrives = day(arriveAlice);
    int aliceLeaves = day(leaveAlice);
    int bobArrives = day(arriveBob);
    int bobLeaves = day(leaveBob);
    int daysTogether = 1 + (min(aliceLeaves, bobLeaves) - max(aliceArrives, bobArrives));
    return max(daysTogether, 0);        //the one who leaves earlier leaves after the one who arrives late
}

int main(){


    return 0;
}