#include<iostream>
#include<string>
#include<vector>
using namespace std;

//LEETCODE 3: Longest Substring Without Repeating Characters

//O(N), O(1)
int LengthOfLongestSubstring(string& s){
    int n = s.size();
    int left = 0, right = 0;
    int maxLength = 0;
    int currLength = 0;
    vector<bool> presentInSubstr(256, false);
    while(right<n && left<n){
        if(!presentInSubstr[s[right]]){
            presentInSubstr[s[right]] = true;
            currLength++;
            maxLength = max(maxLength, currLength);
            right++;
        }
        else{
            presentInSubstr[s[left]] = false;
            left++;
            currLength--;
        }
    }
    return maxLength;
}

//Optimized, use vector to store the index of seen characters
int lengthOfLongestSubstring(string& s) {
    int n = s.size();
    int left = 0, right = 0;
    int maxLength = 0;
    vector<int> lastseen(256, -1);
    while (right < n) {
        if (lastseen[s[right]] >= left) {       //check if element was last seen inside the current window
            left = lastseen[s[right]] + 1;
        }
        // left is now at the index right after where element at right was
        // last seen inside the window now the element is lastseen at
        // current right
        lastseen[s[right]] = right;

        maxLength = max(maxLength, right - left + 1);
        right++;
    }
    return maxLength;
}

int main(){
    string s = "pwwkew";
    cout<<lengthOfLongestSubstring(s);
    return 0;
}