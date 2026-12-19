#include <iostream>
#include <string>
#include <stack>
using namespace std;


//Leetcode 402: Remove K Digits
//if the next char is greater, removing it yields a smaller number
string nxtgreater(string num){
    int n = num.size();
    stack<int> st;
    string v(n, '#');

    for(int i = 0; i<n; ++i){
        while(!st.empty() && num[st.top()] <= num[i]){  //skips equal elements too!
            v[st.top()] = i+'0';
            st.pop();
        }
        st.push(i);
    }
    return v;
}


// string removeKdigits(string num, int k) {
//     int n = num.size();
//     for (int i = 0; i < k; ++i) {
//         int j = 0;
//         while(j<n-2 && num[j] == num[j+1]){
//             j++;
//         }
//         if(num.size() == 1){
//             return "0";
//         }
//         while(j<n-2 && num[j] < num[j+1]){
//             j++;
//         }
//         num.erase(j+1,1);
//        else{
//             num.erase(j, 1);
//         }
//     }
//     while(num[0] == '0' && num.size()>1){
//         num.erase(0, 1);
//     }
//     return num;
// }

string removeKdigits(string num, int k) {
    int n = num.size();
    if(n <= k) return "0";
    for (int i = 0; i < k; ++i) {
        int j = 0;
        while (j < n - 2 && (num[j + 1] >= num[j] || num[j+1] == 0)) { 
            j++;
        }
        if (j == n - 2 && num[n - 1] > num[j])
            ++j;
        num.erase(j, 1);
        n--;
    }
    while(num.size()>1 && num[0] == '0') num.erase(0,1);
    return num;
}

string RemoveKdigits(string num, int k) {
    string ans = "";
    int n = num.size();
    if (n <= k)
        return "0";
    for (char c : num) {
        while (!ans.empty() && ans.back() > c && k > 0) {
            ans.pop_back();
            k--;
        }

        if (ans.length() > 0 ||
            c != '0') { // don't push if c == 0 and it is the first
                        // character in the answer
            ans.push_back(c);
        }
    }
    while (ans.length() > 0 && k > 0) {
        ans.pop_back();
        k--;
    }
    return ans == ""? "0": ans;    
}

int main(){
    string s = "33526221184202197273";
    cout<<s.size()<<endl;
    cout<<removeKdigits(s, 19);
}
