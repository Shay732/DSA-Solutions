#include<algorithm>
#include<vector>
using namespace std;

//Shortest Job First(Striver's a2z 959)

//O(n log n), O(1)
long long solve(vector<int>& bt) {
    sort(bt.begin(), bt.end());
    long long totalTime = 0;
    int n = bt.size();
    for(long long i = 0; i < n; ++i){
        totalTime += bt[i] * (n-1-i);
    }
    return totalTime/n;
}