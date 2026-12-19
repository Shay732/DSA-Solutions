#include<iostream>
#include<string>
#include<unordered_map>
#include<vector>
#include<climits>
using namespace std;

//Leetcode 76. Minimum Window Substring

//O(n^2), O(1)

//The min window will start and end with characters from t
string MinWindow(string s, string t) {
    int n = s.size();
    int currentCount = 0;  //no of unique characters in t
    unordered_map<char, int> mp;
    for(char aa: t){
        mp[aa]++;
        if(mp[aa] == 1) currentCount++;
    }
    unordered_map<char, int> currMp = mp;
    vector<int> ans = {};   //first and last index(exclusive) of the min window
    int start = 0, end = 0;
    int cc = currentCount;
    for(int i = 0; i < n; ++i){
        if(!mp[s[i]]){
            continue;
        }
        start = i;
        for(int j = i; j < n; ++j){     //start from i so that it is also currentCounted
            if(currMp[s[j]] > 0){
                if(currMp[s[j]] == 1) currentCount--;
                currMp[s[j]] --;
            }
            if(currentCount == 0){
                end = j+1;
                break;
            }
        }
        currMp = mp;
        if(currentCount) {
            break;        //no substring starting with i have all elements => no substrings starting after it will have them
        }
            currentCount = cc;
        if(ans.empty() || end-start < ans[1] - ans[0]){
            ans = {start, end};
        }
    }
    if(ans.empty()) return "";
    string result;
    for(int i = ans[0]; i < ans[1]; ++i){
        result.push_back(s[i]);
    }
    return result;
}

//Use vector instead of hasmaps
string minWindoW(string s, string t) {
    int n = s.size();
    int count = 0;  //no of unique characters in t
    int mp[256] = {0};
    for(char aa: t){
        mp[aa]++;
        if(mp[aa] == 1) count++;
    }
    
    int minStart = -1, minLen = INT_MAX;   //first and last index(exclusive) of the min window
    //int start = 0, end = 0;
    for(int i = 0; i < n; ++i){
        if(!mp[s[i]]){
            continue;
        }
        int currMp[256];
        copy(begin(mp), end(mp), begin(currMp));
        int currentCount = count;
        int end = -1;
        //start = i;
        for(int j = i; j < n; ++j){     //start from i so that it is also currentCounted
            if(currMp[s[j]] > 0){
                if(currMp[s[j]] == 1) currentCount--;
                currMp[s[j]] --;
            }
            if(currentCount == 0){
                end = j+1;
                break;
            }
        }
        if(currentCount) {
            break;        //no substring starting with i have all elements => no substrings starting after it will have them
        }
        if(end - i < minLen){
            minStart = i;
            minLen = end - i;
        }
    }
    if(minStart == -1) return "";
    
    return s.substr(minStart, minLen);
}

//O(n+m), O(1)
string minWindow(string s, string t){
    int n = s.size(); int m = t.size();
    int freq[256] = {0};
    
    for(char c: t){
        freq[c]++;      //count of characters still required, becomes negative if we get extra characters
    }

    int minStart = -1, minLen = n+1;
    int required = m;
    int left = 0, right = 0;
    
    while(right < n){
        if(freq[s[right]] > 0){
            required--;
        }

        freq[s[right]]--;
        right++;

        while(required == 0){
            if(right - left < minLen){
                minStart = left;
                minLen = right - left;
            }

            freq[s[left]]++;

            if(freq[s[left]] > 0){
                required++;
            }
            left++;
        }
    }
    return minLen == n+1 ? "": s.substr(minStart, minLen);
}
int main(){
    string s = "a";
    string t = "aa";
    string res = minWindow(s,t);
    for(char c: res) cout<< c;
    return 0;
}