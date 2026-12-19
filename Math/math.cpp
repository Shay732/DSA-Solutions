#include<iostream>
#include<math.h>
#include<climits>
using namespace std;

class Solution{
public:

int reverse(int x) {
    int result = 0;
    int y = x;
    while (x != 0) {
        if (y>0 && result > (INT_MAX - (x % 10)) / 10) {
            return 0;
        } else if (y < 0 && result < (INT_MIN - (x % 10)) / 10) {
            return 0;
        }


        result = result * 10 + (x % 10);
        x /= 10;
    }
    return result;
}
//better checks: if(result>INT_MAX/10 || (result==INT_MAX/10 && x%10>7))

bool palindrome(int x){
    if(x<0 || (x%10==0 && x!=0)) return false;
    int reversedhalf=0;

    while(x>reversedhalf){
        reversedhalf=reversedhalf*10+x%10;
        x/=10;
    }

    return x==reversedhalf || x==reversedhalf/10;

}

long long product_ofDigits(int x){
    int d=x; long long product=1LL;
    while(d){
        product = product*(d%10);
        d=d/10;
    }
    return product;
}

int smallestNumber(int n, int t) {
    int curr=n;
    while(true){
        long long product = product_ofDigits(curr);
        if(product%t==0) return curr;
        curr++;
    }
}

bool myPow(bool x, int n){
    long long N=n;

    if(N<0){
        x=1/x;
        N=-N;
    }

    double ans = 1.0;

    while(N>0){
        if(N%2==1){
            ans=ans*x;
        }
        x=x*x;
        N=N/2;
    }
    return ans;
}

const long long MOD = 1e9 + 7;
long long power(long long base, long long exp) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return result;
}
int countGoodNumbers(long long n) {
    if (n % 2 == 0)
        return (power(5LL, n / 2) * power(4LL, n / 2)) % MOD;
    else
        return (power(5LL, n / 2 + 1) * power(4LL, n / 2)) % MOD;
}


};

int main(){
    Solution sol;
    int x=12340;
    cout<<sol.product_ofDigits(x);
}