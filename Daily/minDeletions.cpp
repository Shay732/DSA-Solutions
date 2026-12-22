#include<algorithm>
#include<string>
#include<iostream>
#include<vector>
using namespace std;

//Leetcode 3545. Minimum Deletions for At Most K Distinct Characters

class Solution1 {    //O(n), O(n)
public:
    int minDeletion(string s, int k) {
        int n = s.size();        
        vector<int> freq(128, 0);      
        for(char c: s) freq[c]++;

        vector<int> charsOfFreq(n + 1, 0);       //O(n), O(n)
        int numUnique = 0;
        for(int f: freq){           
            if(f > 0) {
                numUnique++;
                charsOfFreq[f]++;
            }
        }

        if(numUnique <= k) return 0;

        int deletions = 0;
        int f = 1;
        while(numUnique > k){       //O(n) worst case
            while(f <= n && charsOfFreq[f] < 1) ++f;
            for(int i = 0; i < charsOfFreq[f] && numUnique > k; ++i){       //f deletions for each character appearing f times reduces the unique character count by one
                deletions += f;
                numUnique--;
            }
            ++f;
        }

        return deletions;
    }
};

class Solution{     //O(n), O(1)
public:
    int minDeletion(string s, int k){
        int n = s.size();
        vector<int> freq(26, 0);
        for(char c: s) freq[c - 'a']++;

        vector<int> counts;     //store each freq individually then sort
        counts.reserve(26);
        for(int f: freq){
            if(f > 0) counts.push_back(f);
        }

        if((int)counts.size() <= k) return 0;
        sort(counts.begin(), counts.end());

        int excess = counts.size() - k;
        int deletions = 0;
        for(int i = 0; i < excess; ++i){
            deletions += counts[i];
        }
        return deletions;
    }
};

int main(){
    Solution sol;
    string s = "sseaa";
    cout<<sol.minDeletion(s, 1);
}