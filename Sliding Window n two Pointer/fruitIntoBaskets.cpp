#include<vector>
#include<iostream>
#include<unordered_map>
using namespace std;

//Leetcode 904: Fruit Into Baskets

//we need to find the longest subarray with just two values
//keep track of count of each element and the number of unique elements
//O
int TotalFruit(vector<int>& fruits) {
    int n = fruits.size();
    int left = 0;
    //int uniqueElements = 0;
    int maxfruits = 0;
    unordered_map<int, int> eleCount;   //element, count
    for(int right = 0; right < n; ++right){
        //if(eleCount[fruits[right]] == 0) uniqueElements++;
        eleCount[fruits[right]]++;

        while(eleCount.size() > 2){  //uniqueElements > 2
            eleCount[fruits[left]]--;
            //if(eleCount[fruits[left]] == 0) uniqueElements--;
            if(eleCount[fruits[left]] == 0){
                eleCount.erase(fruits[left]);
            }
            left++;
        }
        maxfruits = max(maxfruits, right - left + 1);
    }
    return maxfruits;
}

//since fruits[i] < fruits.length, we can use a vector of length n instead of uorderd_map
int totalFruit(vector<int>& fruits){
    int n = fruits.size();
    vector<int> eleCount(n, 0);
    int left = 0;
    int uniqueElements = 0;
    int maxfruits = 0;
    for(int right = 0; right < n; ++right){
        if(eleCount[fruits[right]] == 0) uniqueElements++;
        eleCount[fruits[right]]++;

        while(uniqueElements > 2){
            eleCount[fruits[left]]--;
            if(eleCount[fruits[left]] == 0) uniqueElements--;
            left++;
        }

        maxfruits = max(maxfruits, right - left + 1);
    }
    return maxfruits;
}


int main(){
    vector<int> f = {1,2,3,2,2};
    cout<<totalFruit(f);
}