#include <bits/stdc++.h>
using namespace std;

class Solution{
public:

string ssort(string s) {
    string temp;

    vector<int> v(256, 0);
    for (char c : s)
        v[c]++;
    for (int i = 0; i < v.size(); ++i) {
        temp.append(v[i], i);
    }
    return temp;
}

bool isPalindrom(string& s){
    string a=s;
    reverse(a.begin(), a.end());
    if(s==a){return 1;}
    else{return 0;}    
}
int normalize(char x) {
    if (x >= 'A' && x <= 'Z') {
        return x - 'A' + 'a';
    } else if ((x >= 'a' && x <= 'z') || (x >= '0' && x <= '9')) {
        return x;
    } else {
        return -1;
    }
}
bool isPalindrome1(string s) {
    int front = 0;
    int back = s.size() - 1;

    while (front < back) {
        while (front < back && normalize(s[front]) == -1) front++;
        while (front < back && normalize(s[back]) == -1) back--;

        if (normalize(s[front]) != normalize(s[back])) {
            return false;
        }
        front++;
        back--;
    }
    return true;
}


string removeOuterParentheses(string s) {
    string result="";int level=0;
    for (char ch: s){
        if(ch=='('){
            if(level>0){result+=ch;}
            level++;
        }
        else if(ch==')'){
            level--;
            if(level>0)result+=ch;
        }
    }
    return result;
}

string largestOddNum(string& s){
    string words=""; string word="";// int index=-1;
    for (char c: s){
        if(c=='0' && word.length()==0){}
        else{word.push_back(c);}
        //words.push_back(word);
        if ((int)word[word.size()-1]%2) words=word;//index=words.size()-1;
    }
    //if(index==-1) return "";
    return words;
}
string largestOddNumber(string& s) {
    int start = -1, end = 0, i = 0;
    for (char c : s) {
        if (c == '0' && start == -1) {
        }
        else if (c != '0' && start == -1) {
            start = i;
        }
        if ((int)c % 2)
            end = i+1;
        i++;
    }
    cout << start << " " << end << endl;
    if (start == -1) {
        return "";
    }
    return s.substr(start, end - start );
}
string LON(string& s){
    int start=-1, end=0, n=s.size();
    for(int i=n-1; i>=0; i--){
        if(s[i]%2){
            end=i+1;
            break;
        }
    }
    for(int j=0; j<n; j++){
        if(s[j]!='0'){
            start=j;
            break;
        }
    }
    return s.substr(start, end - start);
}

string longestCommonPrefix(vector<string>& strs) {
    bool end = 1;
    int j = 0;
    int i = 0;
    int n = strs.size();
    while (end) {
        if (j >= (int)strs[i].size() - 1)
            end = 0;
        for (i = 0; i < n - 1; i++) {
            if (j == (int)strs[i + 1].size() - 1) {
                end = 0;
            }
            if (strs[i][j] != strs[i + 1][j]) {
                end = 0;
                j--;
                break;
            }
        }
        j += 1;
    }
    return strs[0].substr(0, j);
}
string longestCommonPrefix1(vector<string>& strs) {
    if (strs.empty())return "";
    int n = strs.size();
    int m=strs[0].size();
    for(int j=0; j<m; j++){
        for (int i = 1; i < n; i++) {
            if (strs[0][j] != strs[i][j] || j>=(int)strs[i].size()) {
                return strs[0].substr(0, j);
            }
        }
    }
    return strs[0];
}
//A less optimal algo sorts the vector in order, the first and last elements are the furthest in terms of having common elements, so only compare them T:O(NMlogN)

int romanToInt(string s) {
    int n = (int)s.size();
    if (n == 0) {
        return 0;
    }
    vector<int> val(128, 0);
    val['I'] = 1;
    val['V'] = 5;
    val['X'] = 10;
    val['L'] = 50;
    val['C'] = 100;
    val['D'] = 500;
    val['M'] = 1000;
    int ans = val[s[n - 1]];
    for (int i = n - 2; i >= 0; i--) {
        if (val[s[i]] >= val[s[i + 1]])
            ans = ans + val[s[i]];
        else
            ans = ans - val[s[i]];
    }
    return ans;
}

bool isIsomorphic(string s, string t) {
    int n = s.size();
    if (n != t.size()) return 0;
    vector<int> m(128), p(128,0);//unordered_map<char, char> m, p;

    for (int i = 0; i < n; i++) {
        if (m[s[i]] == 0) m[s[i]] = t[i];       //if (m.count(s[i])==0)
        else if (t[i] != m[s[i]]) return 0;
        
        if (p[t[i]] == 0) p[t[i]] = s[i];
        else if (s[i] != p[t[i]]) return 0;
    }
    return 1;
}
bool isIsomorph(string s, string t){} //Use postion tracking 

string frequencySort(string s) {
    unordered_map<char, int> m;
    for(char c: s) m[c]++;

}

// string reverseWords(string s){
//     string result="";
//     string current="";
//     int n = s.size();
//     int i=0;
//     while(s[i]==' ') i++;
//     for(i; i<n; ++i){
//         char c=s[i];
//         if(c!=' '){
//             current.push_back(c);
//         }
//         if(c==' ' || i==n-1){
//             result=current+" "+result; current="";
//         }
//     }
//     return result;
// }
string reverseWords(string s){
    string result="";
    string current="";
    int n = s.size();
    int i=0; bool a=0;
    while(s[i]==' ') {i++;}
    for(i; i<n; ++i){
        char c=s[i];
        if(c!=' '){
            
            if(a){
                result=current+" "+result;
                current="";
                a=0;
            }
            current.push_back(c);
        }
        if(c==' ') a=1;
    }
    result=current+" "+result;
    result.pop_back();
    return result;
}

//O(N^2), O(N) worst case; O(N), O(N) avg
bool rotateString1(string s, string goal) {
    int n = s.size();
    int m = goal.size();
    if (n != m)
        return 0;
    int j=0;
    vector<int> v;
    for(int i=0; i<n; ++i){
        if(goal[i]==s[0]) v.push_back(i);
    }

    // for (int i = 0; i < n; ++i) {
    //     if (s[0] == goal[i])
    //         j = i; // j is the index at which the element which is at 0
    //                 // index in s is in goal
    // }

    for(int kk=0; kk<v.size(); kk++){
        j=v[kk];
        for (int i = 0; i < n; ++i) {
            if (j == n)
                j -= n;
            if (s[i] != goal[j]){ 
                break;//return 0;
            }
            if(i==n-1) return true;
            ++j;
        }
    }
    return 0;
}
//O(N), O(N)
bool rotateString(string s, string goal) {
    if(s.size()!=goal.size()) return 0;
    string ss = s + s;
    int k = 0;
    for (int i = 0; i < ss.size(); ++i) {
        if (ss[i] == goal[k]) {
            k++;
            if (k == goal.size())
                return 1;
        }
        else if(ss[i]==goal[0]) k=1;
        else{k=0;}
    }
    return 0;
}
bool rotateString2(string s, string goal) {
    if (s.size() != goal.size()) return false;
    return (s + s).find(goal) != string::npos;
}

string frequencySort1(string s) {
    vector<vector<char>> v(s.size()+1);
    unordered_map<char, int> m;
    for (char c : s) {
        m[c]++;
    }
    for (auto it = m.begin(); it != m.end(); it++) {
        v[it->second].push_back(it->first);
    }
    string result;
    result.reserve(s.size());
    for (int i = v.size() - 1; i >= 0; i--) {
        for (char c : v[i]) {
            result.append(i,c);
        }
    }
    return result;
}

int maxDepth(string s) {
    int maxD=0, currD=0;
    for(char c: s){
        if(c=='('){
            currD++;
        }
        else if(c==')'){
            maxD=max(currD, maxD);
            currD--;
        }
    }
    return maxD;
}

//O(N), O(1)
bool isAnagram(string s, string t) {
    int n=s.size(), tn=t.size();
    if(n!=tn) return false;
    vector<int> v(256,0);
    for(int i=0; i<n; ++i){
        v[s[i]]++; v[t[i]]--;
    }
    for(int j=0; j<256; ++j){
        if(v[j] != 0) return false;
    }
    return true;
}
//O(N), O(N)
bool isAnagram1(string s, string t){
    if(s.size()!=t.size()) return false;
    return ssort(s)==ssort(t);
}



int minimumPushes(string word) {
    vector<int> freq(26,0);
    //unordered_map<char, int> mapp;
    for(char c: word){
        //mapp[c]++;
        freq[c-'a']++;
    }
    sort(freq.rbegin(), freq.rend());
    int totalpushes=0;
    // for(int i=0; i<4; ++i){
    //     for(int j=0; j<8; ++j){
    //         if(j+8*i>=26 || freq[j+8*i]==0) return totalpushes;
    //         totalpushes+=freq[j+i*8]*(i+1);
    //     }
    // }
    for(int i=0; i<26; ++i){
        if(freq[i] == 0) break;
        totalpushes+=freq[i]*(i/8+1);
    }
    return totalpushes;
}
};

int main(){
    string a="anagram"; string b="naargam";
    Solution sol;
    cout<<sol.isAnagram(a, b);
    return 0;
}