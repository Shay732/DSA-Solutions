#include<cmath>
#include<iostream>
#include<numeric>
#include<algorithm>
#include<climits>
using namespace std;

//Leetcode 1201. Ugly Number III

class SolutionLinear {
private:
    bool isUgly(int n, int a, int b, int c){
        if(n%a == 0 || n%b == 0 || n%c == 0){
            return true;
        }
        return false;
    }
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        int num = min({a,b,c});
        int count = 0;
        while(count <= n){
            if(isUgly(num, a, b, c)){
                count++;
                if(count == n){
                    return num;
                }
            }
            num++;
        }
    }
};


class Solution{
private:
    long long lcm(long long x, long long y){
        return(x / gcd(x, y)) * y;
    }
public:
    int nthUglyNumber(int n, int a, int b, int c){
        long long ab = lcm(a, b);
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);
        long long abc = lcm(ab, c);
        
        int low = min({a, b, c});
        int high = 2e9;
        
        while(low <= high){
            int mid = (high - low)/2 + low;
            long long count = mid/a + mid/b + mid/c - mid/ab - mid/ac - mid/bc + mid/abc;
            if(count < n){
                low = mid + 1;
            }
            else{
                high = mid - 1;
            }
        }
        return low;
    }
};


int main(){
    Solution sol;
    cout<<sol.nthUglyNumber(4,2,3,4);
    return 0;
}