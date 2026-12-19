#include<unordered_set>
#include<algorithm>
#include<string>
#include<vector>
#include<queue>
#include<iostream>
using namespace std;

//Leetcode 127. Word Ladder

//every word a node of an undirected graph, starting from the beginWord, we find the shortest path to endWord
//two nodes(words) are connected if they differ by only one character
class Solution1 {
private:
    bool dist1(string& a, string& b) {
        int count = 0;
        int n = a.size();
        for (int i = 0; i < n; ++i) {
            if (a[i] != b[i])
                count++;
            if (count > 1)
                return false;
        }
        return count == 1;
    }

    vector<vector<int>> createGraph(vector<string>& wordList) {
        int n = wordList.size();
        vector<vector<int>> graph(n);
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (dist1(wordList[i], wordList[j])) {
                    graph[i].push_back(j);
                    graph[j].push_back(i);
                }
            }
        }
        return graph;
    }

public:
    int ladderLength(string beginWord, string endWord,
                     vector<string>& wordList) {
        int n = wordList.size();
        int stInd = -1;
        for (int i = 0; i < n; ++i) {
            if (wordList[i] == beginWord) {
                stInd = i;
                break;
            }
        }

        if (stInd == -1) {
            wordList.push_back(beginWord);
            stInd = n++;
        }

        vector<vector<int>> adj = createGraph(wordList);

        queue<int> q;
        vector<bool> visited(n, false);

        q.push(stInd);
        visited[stInd] = true;

        int dist = 1;

        while (!q.empty()) {
            int levelSize = q.size();
            for (int i = 0; i < levelSize; ++i) {
                int word = q.front();
                q.pop();
                for (int nextWord : adj[word]) {
                    if (wordList[nextWord] == endWord) {
                        return dist + 1;
                    }
                    if (!visited[nextWord]) {
                        visited[nextWord] = true;
                        q.push(nextWord);
                    }
                }
            }
            dist++;
        }
        return 0;
    }
};

class Solution2{     //O(n * l^2), O(n * l)
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        int n = wordList.size();
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if(dict.count(endWord) == 0) return 0;

        queue<string> q;
        q.push(beginWord);
        dict.erase(beginWord);

        int count = 1;
        while(!q.empty()){
            int levelSize = q.size();
            for(int i = 0; i < levelSize; ++i){    
                string word = q.front();
                q.pop();

                for(int j = 0; j < word.size(); ++j){     //runs L times
                    char orig = word[j];
                    for(char c = 'a'; c <= 'z'; ++c){
                        if(orig == c) continue;
                        word[j] = c;
                        if(word == endWord) return 1 + count;       //O(L) comparison
                        if(dict.count(word)){
                            dict.erase(word);
                            q.push(word);
                        }
                    }
                    word[j] = orig;
                }
            }
            count++;
        }
        return 0;
    }
};

class Solution{     //O(n * l^2), O(n * l) bidirectional 
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList){
        int n = wordList.size();
        int l = beginWord.size();
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if(dict.count(endWord) == 0) return 0;

        unordered_set<string> frontSet;
        unordered_set<string> backSet;
        frontSet.insert(beginWord);
        backSet.insert(endWord);
        dict.erase(beginWord);
        dict.erase(endWord);

        int count = 1;
        while(!frontSet.empty() && !backSet.empty()){
            if(frontSet.size() > backSet.size()){
                swap(frontSet, backSet);
            }

            unordered_set<string> nSet;
            for(string word: frontSet){
                
                for(int j = 0; j < l; ++j){
                    char orig = word[j];
                    for(char ch = 'a'; ch <= 'z'; ++ch){
                        if(ch == orig) continue;
                        word[j] = ch;
                        if(backSet.count(word)) return count + 1; 
                        if(dict.count(word)){
                            dict.erase(word);
                            nSet.insert(word);
                        }
                    }
                    word[j] = orig;
                }
            }            
            count++;
            frontSet = move(nSet);
        }
        return 0;
    }
};

int main(){
    Solution sol;
    string beginWord = "hit";
    string endWord = "cog";
    vector<string> wordList = {"hot", "dot", "dog", "lot", "log", "cog"};

}