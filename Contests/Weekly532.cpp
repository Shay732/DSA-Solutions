#include<bits/stdc++.h>
using namespace std;

//Leetcode Weekly 532 

class Solution {
private:
    int sumDigits(int a){
        int sum = 0;
        while(a){
            sum += a % 10;
            a /= 10;
        }
        return sum;
    }

    vector<int> nPrimes(int d){     //return list of all primes <= d 
        if(d < 2) return {};
        vector<int> primes;
        primes.push_back(2);
        
        int i = 3;
        while(primes.back() < d){
            bool isPrime = true;
            for(int p: primes){
                if(p > sqrt(d)) break;
                if(i % p == 0){
                    isPrime = false;
                    break;
                }
            }
            if(isPrime) primes.push_back(i);
            i += 2;
        }

        return primes;
    }

public:
    int longestGoodSubsequence(vector<int>& nums) {
        int n = nums.size();
        return (1 + n)/2;
    }

    long long countPairs(vector<int>& nums, int d) {
        int n = nums.size();
        long long count = 0;
        vector<int> sumOfDigits(n, -1);
        for(int i = 0; i < n; ++i){
            for(int j = i + d; j < n; ++j){
                int a = sumOfDigits[i] == -1? sumOfDigits[i] = sumDigits(nums[i]): sumOfDigits[i];
                int b = sumOfDigits[j] == -1? sumOfDigits[j] = sumDigits(nums[j]): sumOfDigits[j];
                if(a == b){
                    count++;
                }
            }
        }
        return count;
    }


    //find the maxDiff between any two num in nums, find all the "primes" <= maxD
    //make adjList with adj[i] = list of all indices(j) such that abs(nums[i] - nums[j]) is in primes
    //find the longest path from any ind i(adj[i] is not empty) to ind j (adj[j] is empty) using multisource BFS
    int longestGoodSubsequence2(vector<int>& nums) {       
        int n = nums.size();
        int smallest = 1e8, largest = -1;
        for (int num : nums) {
            if (num > largest)
                largest = num;
            if (num < smallest)
                smallest = num;
        }

        int maxDiff = largest - smallest;
        vector<int> primes = nPrimes(maxDiff);
        vector<vector<int>> adj(n); // adj[i] has all the indices such that
                                    // abs(nums[i] - nums[j]) is prime

        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (find(primes.begin(), primes.end(),
                         abs(nums[i] - nums[j])) != primes.end()) {
                    adj[i].push_back(j);
                }
            }
        }

        //check
        // for(int a = 0; a < adj.size(); ++a){
        //     vector<int> i = adj[a];
        //     cout<<a<<": ";
        //     for(int j: i){
        //         cout<<j <<" ";
        //     }
        //     cout<<endl;
        // }


        int longestPath = 1; // no of elements in the longest path
        queue<int> q;
        for(int i = 0; i < n; ++i){
            if(!adj[i].empty()) {q.push(i);}
        }

        //check
        //cout<<"Q "<<q.front()<<endl;

        int dist = 1;
        while (!q.empty()) {
            int levelSize = q.size();
            for (int i = 0; i < levelSize; ++i) {
                int curr = q.front();
                q.pop();

                for (int j : adj[curr]) {
                    // if j is the end of a subsequence, ie no edges from it
                    if (adj[j].empty()) {
                        longestPath = dist + 1;
                    } else {
                        q.push(j);
                    }
                }
            }
            dist++;
        }

        return longestPath;
    }
};

int main(){
vector<int> nums = {2,1,8,5};
Solution sol;
    cout<<sol.longestGoodSubsequence2(nums);
}