using namespace std;

//Leetcode 70. Climbing Stairs

//number of ways to climb n stairs is 
//you can take one step from (n-1)th step
//and you can take two steps directly from (n-2)th step
//cS(n-1) + cS(n-2) => Fibonacci

int climbStairs(int n){
    int last = 1;
    int secondLast = 1;
    for(int i = 2; i <= n; ++i){
        int temp = last + secondLast;
        secondLast = last;
        last = temp;
    }
    return last;
}