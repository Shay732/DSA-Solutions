#include<vector>
#include<algorithm>
using namespace std;

//Leetcode 455. Assign Cookies
//O(ng log ng + ns log ns), O(1) or O(log ng + log ns) depending on what algo sort uses
int findContentChildren(vector<int>& g, vector<int>& s){
    sort(g.begin(), g.end());
    sort(s.begin(), s.end());
    int i = 0, j = 0;
    int count = 0;
    int ng = g.size();
    int ns = s.size();
    while(i < ng && j < ns){
        if(s[j] >= g[i]){
            count++;
            i++;
        }
        j++;
    }
    return count;
}