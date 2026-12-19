#include<iostream>
#include<string>
using namespace std;

//Leetcode 3498. Reverse Degree of a String

//O(n), O(1)
int reverseDegree(string s) {
    int revDeg = 0;
    int n = s.size();
    for(int i = 1; i <= n; ++i){
        char c = s[i-1];
        int pos = 'a' - c + 26;
        revDeg += i * pos;
    }
    return revDeg;
}

int main(){
    string s = "zaza";
    cout<<reverseDegree(s);
    return 0;
}