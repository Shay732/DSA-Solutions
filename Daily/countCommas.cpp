#include<iostream>
using namespace std;

//Leetcode 3871: Count Commas in Range II

long long countCommas(long long n) {
    long long a = 1000;
    long long total = 0;
    while (n >= a) {
        total += n - a + 1;
        a *= 1000;
    }
    return total;
}

int main(){
    cout<<countCommas(1005);
    return 0;
}






