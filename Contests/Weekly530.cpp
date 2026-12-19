#include<unordered_set>
#include <iostream>
#include<vector>
#include<algorithm>
#include<cmath>
using namespace std;

class Solution {
private:
    int rev(int a){
        int ans = 0;
        while(a){
            ans = (ans*10) + (a%10);
            a /=  10;
        }
        return ans;
    }

public:
    int findMirrorException(vector<int>& nums) {
        unordered_set<int> st;
        for(int num: nums){
            st.insert(num);
        }
        for(int num: st){
            if(st.find(rev(num)) == st.end()){
                return num;
            }
        }
        return -1;
    }

    int countValidStrings(int n, int k) {
        int MOD = 1e9 + 7;
        int a = 26;
        long long total = 1;
        int remaining = n + k;
        for (int i = 0; i < n; i += k) {
            remaining = remaining - k;
            int power = min(k, remaining);
            for (int i = 0; i < power; ++i) {
                total *= (a % MOD);
                total = total % MOD;
            }
            a = 25;
        }
        return total;
    }

    // void mxR(int mxReven, int reven, vector<int>& positions, vector<int>& revenue, int gap, int boost, int city){
    //     if(city >= positions.size()){
    //         return;
    //     }

        
    // }
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        
    }
};

int main(){
    Solution sol;
    vector<int> v = {19,18,18,18,91};
    cout<<sol.countValidStrings(3, 2);

}