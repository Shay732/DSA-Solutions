#include<iostream>
using namespace std;

int f(int n){
    int funky = 0;
    for(int i = 1; i <= n; ++i){
        if(i%2 == 0 || i%3 ==0){
            funky++;
        }
    }
    return funky;
}