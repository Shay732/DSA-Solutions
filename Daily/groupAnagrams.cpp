#include<algorithm>
#include<unordered_map>
#include<vector>
#include<string>
using namespace std;

//Leetcode 49. Group Anagrams

class Solution1 {   //O(n^2 * k), O(n)   k is the max length of a string
private:
    bool areAnagrams(string& a, string& b){     //O(k), O(1)
        int k = a.size();
        if(k != b.size()) return false;
        
        vector<int> count(256, 0);
        for(int i = 0; i < k; ++i){
            count[a[i]]++;
            count[b[i]]--;
        }

        for(int i: count) if (i> 0) return false;
        return true;
    }

public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        int n = strs.size();
        vector<int> done(n, false);
        vector<vector<string>> res;
        for(int i = 0; i < n; ++i){ 
            if(!done[i]){
                done[i] = true;
                vector<string> currAnagrams;
                currAnagrams.push_back(strs[i]);
                for(int j = i + 1; j < n; ++j){
                    if(!done[j]){
                        if(areAnagrams(strs[i], strs[j])){
                            done[j] = true;
                            currAnagrams.push_back(strs[j]);
                        }
                    }
                }
                res.push_back(currAnagrams);
            }
        }
        return res;
    }
};

struct VectorHash {
    size_t operator()(const vector<int>& v) const {
        size_t seed = 0;
        for (int x : v) {
            seed ^= hash<int>{}(x) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        }
        return seed;
    }
};

class Solution2 { // O(n*k), O(n*k)
private:
    vector<int> count(string& s) {
        vector<int> freq(26, 0);
        for (char c : s) {
            freq[c - 'a']++;
        }
        return freq;
    }

public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        int n = strs.size();

        unordered_map<vector<int>, vector<string>, VectorHash> mp;
        for (int i = 0; i < n; ++i) {
            vector<int> freq = count(strs[i]);
            mp[freq].push_back(strs[i]);
        }

        vector<vector<string>> res;
        for (auto& it : mp) {
            res.push_back(move(it.second));
        }
        return res;
    }
};

class Solution{     //O(n*k), O(n*k) without using custom hash
private:
    string count(string& s) {
        vector<int> freq(26, 0);
        for (char c : s) {
            freq[c - 'a']++;
        }

        string f;

        for(int i: freq){
            f += to_string(i);
            f.push_back('#');
        }
        return f;
    }

public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        int n = strs.size();

        unordered_map<string, vector<string>> mp;
        for (int i = 0; i < n; ++i) {
            string freq = count(strs[i]);
            mp[freq].push_back(strs[i]);
        }

        vector<vector<string>> res;
        for (auto& it : mp) {
            res.push_back(move(it.second));
        }
        return res;
    }
};

class Solution3{        //O(n * klogk), O(n *k)
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs){
        int n = strs.size();
        unordered_map<string, vector<string>> mp;        
        
        for(int i = 0; i < n; ++i){
            string s = strs[i];
            sort(s.begin(), s.end());
            mp[s].push_back(strs[i]);
        }

        vector<vector<string>> res;
        for(auto& it: mp){
            res.push_back(it.second);
        }
        return res;
    }
};