#include<string>
#include<vector>
#include<unordered_set>
#include<iostream>
#include<stack>
using namespace std;

//Leetcode 3561. Resulting String After Adjacent Removals

class Solution1 {        //Horrible time complexity
private:
    string removeAdj(string s, vector<int> remove){
        int rs = remove.size();
        int n = s.size();
        if(rs == 0) return s;
        
        string res;
        int rem = 0;
        for(int i = 0; i < n; ++i){
            if(i != remove[rem]){
                res.push_back(s[i]);
            }
            else if(rem < rs - 1){
                rem++;
            }
        }
        return res;
    }

public:
    string resultingString(string s) {
        string st = s;
        while(true){
            vector<int> remove;
            int n = st.size();
            for(int i = 0; i < n - 1; ++i){
                if(abs(st[i] - st[i + 1]) % 24 == 1){
                    remove.push_back(i); 
                    remove.push_back(i + 1);
                    break;
                    //i++;
                }
            }
            if(remove.size() == 0){
                break;
            }
            st = removeAdj(st, remove);
        }
        
        return st;
    }
};

class Solution2 {        //O(n), O(n)
public:
    string resultingString1(string s) { //O(2n)
        int n = s.size();

        stack<char> valid;
        for(char c: s){
            if(valid.empty() || (abs(c-valid.top()) % 24 != 1)){
                valid.push(c);
            }
            else{
                valid.pop();
            }
        }

        int resN = valid.size();
        string res(resN, '0');
        for(int i = resN - 1; i >= 0; --i){
            res[i] = valid.top();
            valid.pop();
        }

        return res;
    }

    string resultingString(string s){       //O(n), O(n)
        int n = s.size();
        string res;

        for(char c: s){
            if(res.empty() || abs(c - res.back()) % 24 != 1){
                res.push_back(c);
            }
            else{
                res.pop_back();
            }
        }

        return res;
    }
};

class Solution{          //O(n), O(1) use s itself as the stack
public:
    string resultingString(string s){
        int n = s.size();
        int top = 0;

        for(int j = 0; j < n; ++j){
            if(top == 0 || abs(s[j] - s[top - 1]) % 24 != 1){
                s[top] = s[j];
                top++;
            }
            else{
                top--;
            }
        }

        return s.substr(0, top);
    }
};


int main(){
    Solution sol;
    string s = "adcb";
    string res = sol.resultingString(s);
    for(char c: res) cout<<c;
    cout<<endl;
    return 0;
}