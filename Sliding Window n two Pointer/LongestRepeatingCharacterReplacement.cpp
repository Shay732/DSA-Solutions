#include<iostream>
#include<string>
#include<unordered_set>
#include<vector>
#include<unordered_map>
#include<algorithm>
using namespace std;

//Leetcode 424. Longest Repeating Character Replacement
//Keep counting if same character and count<k

//Find max length for each unique element
//O(N*26) worst case, O(1) ie O(N), O(1)
int CharacterReplacement(string s, int k) {
    unordered_set<char> st(s.begin(), s.end());
    unordered_map<char, int> mp;
    for(char i: st){
        int n = s.size();    
        int left = 0;
        int count = 0;
        int currEle = i;
        int maxLen = 0;
        for(int right = 0; right < n; ++right){
            if(s[right] != currEle) count++;

            while(count > k){
                if(s[left] != currEle){
                    count--;
                }
                left++;
            }

            maxLen = max(maxLen, right - left + 1);
        }
        mp[currEle] = maxLen;
    }
    int maxx = 0;
    for(auto it: mp){
        maxx = max(maxx, it.second);
    }
    return maxx;
}

//O(N), O(1)  Single Pass
//Don't shrink the window, just shift it until a larger valid window is found
int characterReplacement(string s, int k) {
    const int n = s.size();
    vector<int> count(256, 0);
    int left = 0;
    int maxFreq = 0;
    for (int right = 0; right < n; ++right) {
        count[s[right]]++;

        maxFreq = max(maxFreq, count[s[right]]);

        if ((right - left + 1) - maxFreq >
            k) { // size of window - maxFreq of any character in it == no of
                    // elements that need to be changed(<=k)
            // shift window
            count[s[left]]--;
            left++;
        }
    }
    return min(maxFreq + k, n);
    //OR return n-left; since the window never shrinks, the last element in the window is n-1, right-left+1 == n - left;
}

int main(){
    string s = "AABABBA";
    cout<<characterReplacement(s, 1);
    return 0;
}

