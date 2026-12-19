#include<string>
#include<vector>
#include<iostream>
#include<unordered_set>
using namespace std;


//BiWeekly Contest 194
 


int peakValleyDifference(vector<int>& nums) {
    int peakSum = 0, valleySum = 0;
    int n = nums.size();
    for(int i = 1; i < n-1; ++i){
        if(nums[i] > nums[i-1] && nums[i] > nums[i+1]){
            peakSum += nums[i];
        }
        else if(nums[i] < nums[i-1] && nums[i] < nums[i+1]){
            valleySum += nums[i];
        }
    }
    return peakSum - valleySum;
}


long long countSubarrays(vector<int>& nums, int minK, int maxK) {
    long long count = 0;
    int n = nums.size();
    long long currLen = 0;
    for(int i = 0; i < n; ++i){
        if(nums[i] <= maxK && nums[i] >= minK){
            currLen++;
        }
        else{
            count += (currLen * (currLen + 1)) / 2;
            currLen = 0;
        }
    }
    if(currLen) count += (currLen * (currLen + 1)) / 2; 
    return count;
}




int numDistinct1(string& s, int i, int j){
    unordered_set<char> mp;
    for(int c = i; c <= j; ++c){
        mp.insert(s[c]);
    }
    return mp.size();
}
//O(n^4)?, O(n)
int countMagicalpairs(string s) {
    int n = s.size();
    int count = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            for (int k = j + 1; k < n; ++k) {
                int ds1 = numDistinct1(s, i, j);
                int ds2 = numDistinct1(s, j + 1, k);

                if (ds1 == ds2) {
                    count++;
                }
            }
        }
    }
    return count;
}

vector<vector<int>> numD(string s){
    int n = s.size();
    vector<vector<int>> res(n, vector<int>(n));
    for(int i = 0; i < n; ++i){
        unordered_set<char> mp;
        for(int j = i; j < n; ++j){
            mp.insert(s[j]);
            res[i][j] = mp.size();
        }
    }
    return res;
}
//O(n^3), O(n^2)
int CountMagicalPairs(string s) {
    int n = s.size();
    int count = 0;
    vector<vector<int>> distinct = numD(s);
    for(int i = 0; i < n; ++i){
        for(int j = i; j < n; ++j){
            for(int k = j + 1; k < n; ++k){
                int ds1 = distinct[i][j];
                int ds2 = distinct[j+1][k];
                //if(k == 3 && j == 1 && i == 1) cout<<ds1<<" "<<ds2<<endl;
                if(ds1 == ds2) {
                    count++;
                    cout<<i<<" "<<j<<" "<<k<<endl;
                }
            }
        }
    }
    return count;
}

vector<int> numDistinct(string& s){
    int n = s.size();
    vector<int> uniqueUpto(n);    //no of unique from 0 to index
    unordered_set<char> mp;
    int unique = 0;
    for(int a = 0; a < n; ++a){
        if(mp.find(s[a]) == mp.end()){
            unique++;
            mp.insert(s[a]);
        }
        uniqueUpto[a] = unique;
    }
    return uniqueUpto;
}

//make every possible substring and cont the number of substrings having the same number of distinct elements
int countMagicalPairs(string s){
    int n = s.size();
    vector<int> mp(n);  //mp[i] givees the number of substrings having i distinct characters
    for(int i = 0; i < n; ++i){
        unordered_set<char> st;
        for(int j = i; j < n; ++j){
            st.insert(s[j]);
            mp[st.size()]++;
        }
    }
    int magic = 0;
    for(int i: mp){
        magic += i/2;
    }
    return magic;
}



int main(){
    string s = "abcac";
    //vector<int> v = numDistinct(s);
    cout<<countMagicalPairs(s);
    cout<<endl;
    //for(int i: v) cout<<i<<" ";
    cout<<endl;
    return 0;
}