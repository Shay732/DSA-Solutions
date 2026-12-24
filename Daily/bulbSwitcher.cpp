#include<cmath>
#include<iostream>
#include<unordered_map>
#include<numeric>
#include<vector>
using namespace std;

//LEETCODE 319. Bulb Switcher

class Solution1 {    //Naive O(n^2), O(n) TLE
public:
    int bulbSwitch(int n) {
        vector<bool> bulbs(n + 1, 0);
        for(int round = 1; round <= n; round++){
            for(int i = round; i <= n; i += round){
                bulbs[i] = 1 - bulbs[i];    //toggle
            }
        }
        int ON = 0;
        for(int i = 1; i <= n; ++i){
            ON += bulbs[i];
        }
        return ON;
    }
};

//a bulb at index i will be toggled at every round j where j is a factor of i
class Solution2{        //O(n√n), O(1), still TLE
private:
    int numDistFactors(int n){  //returns no of distinct factors of n in the range [1, n]
        if(n == 1) return 1;
        int count = 2;      //1 and n itself
        for(int i = 2; 1LL * i * i <= n; ++i){
            if(n % i == 0){
                count++;
                if(1LL * i * i != n) count++;
            }
        }
        return count;
    }
public:
    int bulbSwitch(int n){
        int ON = 0;
        for(int i = 1; i <= n; ++i){
            if(numDistFactors(i) % 2 == 1){     //odd toggles => bulb on
                ON++;
            }
        }
        return ON;
    }
};

    // Solution2 sol;
    // for(int i = 1; i < 99; ++i){
    //     cout<<i<<": "<<sol.bulbSwitch(i)<<endl;
    // }
    //this tells me that the ans is:
    // 1 for n = [1,3]  - 3 numbers   3 is 2(1) + 1    
    // 2 for n = [4,8]  - 5 numbers   5 is 2(2) + 1         
    // 3 for n = [9,15] - 7 nos                             
    // 4 for the next 9 numbers                         
    // 5 for the next 11 numbers
class Solution3 {       //O(√n), O(1)
public:
    int bulbSwitch(int n) {
        if(n == 0) return 0;
        int ans = 1;
        for (int i = 4; i <= n; i += 2 * (ans) + 1) {
            ans++;
        }
        return ans;
    }
};

//from the same pattern
class Solution{         //O(1), O(1) !!
public:
    int bulbSwitch(int n){
        return sqrt(n);
    }
};
//This works because only perfect squares have an odd number of factors, 9 has (1,9), (3,3)[this pair has the same number twice] => 1,3,9


int main(){
    Solution3 sol;
    for(int i = 1; i < 99; ++i){
        cout<<i<<": "<<sol.bulbSwitch(i)<<endl;
    }
}