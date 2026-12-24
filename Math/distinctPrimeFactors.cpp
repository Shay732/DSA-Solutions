#include<cmath>
#include<unordered_set>
#include<vector>
#include<iostream>
using namespace std;

//Leetcode 2521. Distinct Prime Factors of Product of Array

//Sieve is bad to check if a single huge number is prime TLE
class Solution1 {        //O(n + prod log log prod), O(prod)
public:
    int distinctPrimeFactors(vector<int>& nums) {
        int n = nums.size();
        
        int prod = 1;
        for(int num: nums){     //O(n) time
            prod *= num;
        }

        int distPF = 0;
        vector<bool> isPrime(prod + 1, true);   //O(prod), O(prod)
        isPrime[0] = false;
        isPrime[1] = false;
        for(int i = 2; i <= prod; i++){     //O(prod log log prod)
            if(isPrime[i]){
                if(prod % i == 0) distPF++;
                for(int j = i * i; j <= prod; j += i){
                    isPrime[j] = false;
                }
            }
        }

        return distPF;
    }
};

class Solution{     //O(n √m), O(k)    k: number of distinct prime factors, m: max(nums)
public:
    int distinctPrimeFactors(vector<int>& nums){
        unordered_set<int> primes;  //store the unique prime factors
        for(int num: nums){
            for(int d = 2; 1LL * d * d <= num; ++d){
                if(num % d == 0){
                    primes.insert(d);
                    while(num%d ==0){
                        num/=d;     //remove this prime factor from num, so no multiple of d ever passes num % d check
                    }
                }
            }
            if(num > 1){
                primes.insert(num);
            }
        }

        return (int)primes.size();
    }
};

int main(){
    Solution sol;
    vector<int> nums = {2};
    cout<<sol.distinctPrimeFactors(nums);
}