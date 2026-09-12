#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <climits>
#include <unordered_set>
#include <cmath>
#include <numeric> //for accumulate
using namespace std;

class Solution{
public:

string convert2binary(int num){
    string s = "";
    while(num>1){
        if(num%2 == 1){ s.push_back('1');}
        else s.push_back('0');
        num /= 2;
    }
    s.push_back('1');
    reverse(s.begin(), s.end());
    return s;
}

int convert2decimal(string bin){
    int num = 0;
    for(int i = bin.size() - 1; i>=0; i--){
        num += (1 << (bin.size()-1-i)) * (bin[i]- '0');
        //cout<<i<<" "<<(1 << (bin.size()-1-i))<<" "<<bin[i]<<" "<<num<<endl;
    }
    return num;
}

bool ithset(int n, int i){
    if(n & (1<<i) > 0) return true;
    return false;
}

bool isOdd(int n){
    return ithset(n, 0);
}

//assumes int to be 32 bits
bool isPowerOfTwo(int n){
    for(int i = 0; i < 31; ++i){
        if(((1<<i) ^ n) == 0){
            return true;
            break;
        }
    }
    return false;
}
//BETTER
bool isPoweroftwo(int n){
    return (n>0) && ((n & n-1) == 0)? true: false;
}

int setBits(int n){
    int cnt = 0;
    for(int i = 0; i < 32; ++i){
        if(((n >> i) & 1) != 0){
            cnt++;
        }
    }
    return cnt;
}
//Better, only runs c times
int setbits(int n){
    int c = 0;
    while(n){
        n = n & n-1;
        c ++;
    }
    return c;
}

int setRightmostUnsetBit(int n){
    int a = n+1;
    return a | n;
}

void swap(int& a, int& b){
    a= a^b;
    b= a^b;
    a= a^b;
}

int divide(int dividend, int divisor){
    if(divisor == dividend) return 1;
    if(dividend == INT_MIN && divisor == -1) return INT_MAX;

    bool ispos = (divisor>=0) == (dividend>=0);     //Same sign
    int n = dividend<0? dividend: ~dividend+1;
    int d = divisor<0? divisor: ~divisor+1;
    int quotient = 0;

    int halfmin = -1073741824;

    while(d>=n){
        int currentdiv = d;
        int multiple = -1;
        while(currentdiv >= halfmin && (currentdiv + currentdiv) >= n){
            currentdiv += currentdiv;
            multiple += multiple;
        }
        n -= currentdiv;
        quotient += multiple;
    }
    return ispos? -quotient: quotient;
}

vector<vector<int>> powerset(vector<int>& nums){
    int n = nums.size();
    vector<vector<int>> res;
    int len = 1<<n;     //length of the power set
    for( int i = 0; i < len; ++i){
        vector<int> curr;
        for(int j = 0; j < n; ++j){
            if(i & (1<<j)){               //check if jth bit set
                curr.push_back(nums[j]);
            }
        }   
        res.push_back(curr);
    }
    return res;
}

int xorsum(int a){
    if(a%4==0) return a;
    if(a%4 == 1) return 1;
    if(a%4 == 2) return a+1;
    if(a%4 ==3) return 0;
}
int xorLR(int l, int r){
    if(l==0) return xorsum(r);
    return xorsum(l-1)^xorsum(r);
}

//O(n), O(1)
int singleNumber2a(vector<int>& nums) {
    int x = 0;
    unordered_set<int> s;
    for(int i: nums){
        if(s.count(i)){
            s.erase(i);
        }
        else{
            s.insert(i);
            x = x^i;
        }
    }
    return x;
}
int singleNumber2b(vector<int>& nums) {
    unordered_set<int> s(nums.begin(), nums.end());
    long long a = accumulate(s.begin(), s.end(), 0LL);
    long long b = accumulate(nums.begin(), nums.end(), 0LL);
    long long x= 3*a - b;
    return x/2;
}
//O(n), O(1)
//bit counting
int singleNumber2c(vector<int>& nums) {
    int ans = 0;
    for(int i = 0; i < 32; ++i){ 
        int sum = 0;

        for(int num: nums){
            sum += ((num>>i) & 1)? 1: 0;
        }

        sum = sum % 3;
        if(sum) ans = ans | (1U << i);
    }
    return ans;
}
//toggle
int singleNumber2d(vector<int>& nums) {
    int ones = 0, twos = 0;
    for(int num: nums){
        ones = (ones^num) & ~twos;
        twos = (twos^num) & ~ones;
    }
    return ones;
}

vector<int> singleNumber3(vector<int>& nums) {
    unsigned int x = 0;
    for(int i: nums) x ^= i;
    int rightmost = (x&(x-1)) ^ x;      //the first bit which is different
    int a = 0, b = 0;
    for(int i: nums){
        if(i & rightmost){
            a = a^i;
        }
        else b=b^i;
    }
    return {b, a};
}   

bool isPrime(int n){
    if(n<2) return false;
    if(n==2) return true;
    if(n%2 == 0) return false; 
    for(int i = 3; i<=sqrt(n); i+=2){
        if(n%i == 0) return false;
    }
    return true;
}

// bool isPrime(int n){
//     if(n<2) return false;
//     if(n==2) return true;
//     if(n%2 == 0) return false;
//     for(int i = 3; i<=sqrt(n); i+=2){
//         if(n%i == 0) return false;
//     }
//     return true;
// }
//     int countPrimes(int n) {
//         int count = 0;
//         if(n>2) count=1;
//         for(int i = 3; i<n; i+=2){
//             if(isPrime(i)) count ++;
//         }
//         return count;
//     }

// int countPrimes(int n){
//     vector<int> primes = {};
//     int count = 0;
//     if(n>2) count = 1;
//     for(int i = 3; i < n; i+=2){
//         bool ispr = 1; int sqr = sqrt(i);
//         if(i%3 == 0 && i!=3 || i%5 == 0 && i!=5 || i%7 == 0 && i!=7 ||
//         i%9 == 0 && i!=9) {
//             ispr = 0;
//             continue;
//         }
//         for(int prime: primes){
//             if(prime > sqr) break;
//             if(i%prime == 0){
//                 ispr = 0;
//                 break;
//             }
//         }
//         if(ispr == 1){
//             primes.push_back(i); count ++;
//         }
//     }
//     return count;
// }
int countPrimes(int n) {
    if(n<=2) return 0;
    vector<char> nonPrimes(n, 0); // primes are set to 0
    nonPrimes[0] = 1;
    nonPrimes[1] = 1;
    int cnt = 1;
    // for(int a = 4; a<n; a+=2){
    //     nonPrimes[a]=1;
    // }
    // if(n>2) cnt++;
    for (int i = 3; i < n; i+=2) {
        if (nonPrimes[i] == 0) { // if i is prime
            cnt++;
            for (long long a = (long long)i*i; a<n; a+=i*2) {
                nonPrimes[a] = 1;
            }
        }
    }
    return cnt;
}

};

int main(){
    Solution sol;
    int a = 7;
    for(int i = 0; i<100; ++i){
        if(sol.isPrime(i))cout<<i<<endl;
    }
}