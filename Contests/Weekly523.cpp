#include<algorithm>
#include <vector>
#include <iostream>
using namespace std;

bool threeFibonacciSum(int n)
{
    if (n == 2 || n == 4)
        return true;
    int f1 = 4, f2 = 6;
    while (f2 < n)
    {
        int temp = f2;
        f2 = f2 + f1;
        f1 = temp;
    }

    return f2 == n;
}

// all primes less <=n sum of selected is <=s
vector<int> maxPrimes(int n, int s)
{
    if (n < 2)
    {
        return {};
    }

    vector<bool> isPrime(n + 1, true);
    isPrime[0] = false;
    isPrime[1] = false;
    for(int i = 2; i * i <=n ; ++i){
        if(isPrime[i]){    
            for(int j = i * i; j <= n; j += i){
                isPrime[j] = false;
            }
        }
    }
    vector<int> primes;
    for(int i = 2; i < n+1; ++i){
        if(isPrime[i]) primes.push_back(i);
    }

    int sum = 0;
    vector<int> res;
    int i = 0;
    int p = primes.size();
    while (sum < s && i < p)
    {
        sum += primes[i];
        if (sum > s)
        {
            sum -= primes[i];
            break;
        }
        res.push_back(primes[i]);
        i++;
    }
    return res;
}


class BusBooking {
public:
    BusBooking(int n) {
        
    }
    
    void toggle(string seat) {
        
    }
    
    int getTotalTime() {
        
    }
    
    int getMinTime() {
        
    }
};

//returns {sum, the chosen primes}
pair<int, vector<int>> mps(vector<int>& primes, int s, int i, int sum, vector<int> ele, vector<vector<pair<int, vector<int>>>>& memo){
    if(i >= primes.size()) return {sum, ele};


    if (memo[sum][i] != pair<int, vector<int>>{-1, {-1}}) {
        return memo[sum][i];
    }

    //either add or not
    pair<int, vector<int>> a = mps(primes, s, i + 1, sum, ele, memo);

    pair<int, vector<int>> b = {sum, ele};
    if(sum + primes[i] <= s){
        ele.push_back(primes[i]);
        b = mps(primes, s, i + 1, sum + primes[i], ele, memo);
        ele.pop_back();
    }

    pair<int, vector<int>> res = a;
    if(a.first == b.first){     //equal sum
        if(a.second.size() == b.second.size()){     //same size
            if(a.second < b.second) res = a;
            else res = b;
        }
        else{
            if(a.second.size() > b.second.size()) res = b;
            else res = a;
        }
    }
    else{
        if(a.first > b.first) res = a;
        else res = b;
    }

    return memo[sum][i] = res;
}

vector<int> maxPrimeSubset(int n, int s) {
    if(n<2) return {};
    vector<bool> isPrime(n+1, true);
    isPrime[0] = false;
    isPrime[1] = false;
    for(int p = 2; p * p <= n; ++p){
        if(isPrime[p]){
            for(int i = p * p; i <= n; i += p){
                isPrime[i] = false;       
            }
        }
    }
    vector<int> primes;
    for(int i = 2; i < n + 1; ++i){
        if(isPrime[i]) primes.push_back(i);
    }

    vector<vector<pair<int, vector<int>>>> memo(1001, vector<pair<int, vector<int>>>(1001, {-1, {-1}}));
    pair<int, vector<int>> P = mps(primes, s, 0, 0, {}, memo);
    return P.second;
}


int main()
{
    vector<int> v = maxPrimeSubset(3, 2);
    for(int i: v) cout<< i<< " ";
    return 0;
}