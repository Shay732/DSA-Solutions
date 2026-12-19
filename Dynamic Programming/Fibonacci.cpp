#include<vector>
#include<iostream>
using namespace std;

//Fibonacci, f(0) = 0

//O(n), O(1)
int f(int n){
    if(n == 0) return 0;
    int last = 1;
    int secondLast = 0;
    for(int i = 2; i < n; ++i){
        int temp = last+secondLast;
        secondLast = last;
        last = temp;
    }
    return last + secondLast;
}

//O(n), O(n)
int fib(int n){
    vector<int> f(n+1, -1);
    f[0] = 0; f[1] = 1;
    for(int i = 2; i <= n; ++i){
        f[i] = f[i-1] + f[i-2];
    }
    return f.back();
}

//O(n), O(2*n) [Memoization]
int F(int n, vector<int> &fib){
    if(n <= 1) return n;

    if(fib[n] != -1) return fib[n];

    return F(n-2, fib) + F(n-1, fib);
}
int Fibonacci(int n){
    vector<int> fib(n+1, -1);
    return F(n, fib);
}


int main(){
    for(int i = 0; i < 15; ++i){
        cout<<i<< " "<<f(i)<<endl;
    }
    cout<<endl;
    return 0;
}