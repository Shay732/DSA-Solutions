#include<iostream>
#include <algorithm>
#include <vector>
using namespace std;

//Leetcode 1358. Numbre of Substrings Containing All Three Characters

//O(N^2), O(1)   ; best case O(N)
int numOfSubstrings(string s) {
    int n = s.size();
    int total = 0;
    for(int i = 0; i < n; ++i){
        int a = 0, b = 0, c = 0;
        for(int j = i; j < n; ++j){
            if(s[j] == 'a') ++a;
            else if(s[j] == 'b') ++b;
            else if(s[j] == 'c') ++c;
            if(a && b && c){
                total += n-j;      //every subarray from i..j, i..j+1, to i..n-1 will have a,b,c if i...j has all three
                break;
            }
        }
    }
    return total;
}

//O(n)
//if [m, i] substring has all three, then [0,i] does too

int numberOfSubstrings(string s){
    int n = s.size();
    int total = 0;
    int lasta = -1, lastb = -1, lastc = -1;
    for(int i = 0; i < n; ++i){
        if(s[i] == 'a') lasta = i;
        else if(s[i] == 'b') lastb= i;
        else if(s[i] == 'c') lastc = i;

        int m = min({lasta, lastb, lastc});
        if(m!=-1)total += m + 1;     //m+1 is the number of substrings starting from [0,m] and ending at the same place(i)
    }   
    return total;
}

//If [i, j] have all three, all substrings ending at [j+1, n-1] and starting at i do too
int numSubstrings(string s){
    int n = s.size();
    int total = 0;
    int left = 0;
    vector<int> freq(3,0);
    for(int right = 0; right < n; ++right){
        freq[s[right] - 'a'] ++;

        while(freq[0] && freq[1] && freq[2]){
            total += n-right; //the optimization in the O(n^2) code
            freq[s[left]-'a']--;
            left++;
        }
    }
    return total;
}