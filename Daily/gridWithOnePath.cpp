#include<vector>
#include<string>
using namespace std;

//Leetcode 3963. Create Grid With Exactly One Path     

//O(m*n), O(1)
vector<string> createGrid(int m, int n) {
    vector<string> res;
    string row1(n, '.');
    res.push_back(row1);
    for(int i = 0; i < m - 1; ++i){
        string s(n, '#');
        s[n-1] = '.';
        res.push_back(s);
    }
    return res;
}

vector<string> creategrid(int m, int n){
    vector<string> res(m, string(n, '#'));
    for(int i = 0; i < n; ++i){ res[m-1][i] = '.';}
    for(int j = 0; j < m - 1; ++j){ res[j][0] = '.';}
    return res;
}