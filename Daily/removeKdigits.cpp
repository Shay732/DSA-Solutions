#include <iostream>
#include<stack>
#include <string>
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
        
//         else{
//             num.erase(j, 1);
//         }
//     }
//     while(num[0] == '0' && num.size()>1){
//         num.erase(0, 1);
//     }
//     return num;
// }
string removeKdigits(string num, int k){
    int n = num.size();
    string nxtgrt = nxtgreater(num);
    for(int i = 0; i < k; ++i){
        int j = 0;
        while(j<n-1 && nxtgrt[j] == j+1){
            j++;
        }
        num.erase(j, 1);
        if(j!=0) nxtgrt[j-1] = '#'; 
    }
    return num;
}

int main(){
    string s = "12345";
    cout<<removeKdigits(s, 2);
}
