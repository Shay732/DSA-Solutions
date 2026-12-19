#include<algorithm>
#include<string>
#include<vector>
#include<queue>
#include<iostream>
#include<unordered_set>
#include<unordered_map>
using namespace std;

//Leetcode 126. Word Ladder II

class Solution {
public:
    vector<vector<string>> findLadders(string beginWord, string endWord,
                                       vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (!dict.count(endWord))
            return {};

        unordered_map<string, int>
            dist; // stores min distance from beginWord in no. of words
        vector<string> q;

        q.push_back(beginWord);
        dist[beginWord] = 1;
        dict.erase(beginWord);

        int level = 2;
        bool found = (endWord == beginWord);
        while (q.size() && !found) {
            vector<string> nq;
            for (string& word : q) {
                for (int j = 0; j < word.size() && !found; ++j) {
                    char orig = word[j];
                    for (char ch = 'a'; ch <= 'z'; ++ch) {
                        if (ch == orig)
                            continue;
                        word[j] = ch;
                        if (dict.erase(word)) {
                            dist[word] = level;
                            if (word == endWord) {
                                found = true;
                                break;
                            }
                            nq.push_back(word);
                        }
                    }
                    word[j] = orig;
                }
            }
            level++;
            q = move(nq);
        }

        if (!found)
            return {};

        vector<vector<string>> res;
        vector<string> path = {endWord};
        dfs(endWord, dist[endWord], dist, path, res, beginWord);
        return res;
    }

private:
    void dfs(const string& curr, int currDist,
             const unordered_map<string, int>& dist, vector<string>& path,
             vector<vector<string>>& res, const string& beginWord) {
        if (curr == beginWord) {
            res.emplace_back(path.rbegin(), path.rend());
            return;
        }

        string prev = curr;
        int targetDist =
            currDist -
            1; // passed currDist as a parameter only so I don't have to hash
               // dist.at(prev) here, saves one hash lookup per recursive call

        for (int j = 0; j < curr.size(); ++j) {
            char orig = prev[j];
            for (char ch = 'a'; ch <= 'z'; ++ch) {
                if (ch == orig)
                    continue;
                prev[j] = ch;

                auto it = dist.find(
                    prev); // cannot use dist[prev] directly because dist is
                           // passed as const and dist[prev] will initialize
                           // dist[prev] if it is not already present
                if (it != dist.end() && it->second == targetDist) {
                    path.push_back(prev);
                    dfs(prev, targetDist, dist, path, res, beginWord);
                    path.pop_back();
                }
            }
            prev[j] = orig;
        }
    }
};

int main(){
    Solution sol;
    string beginWord = "hit";
    string endWord = "cog";
    vector<string> wordList = {"hot", "dot", "dog", "lot", "log", "cog"};

}