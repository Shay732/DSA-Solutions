#include<vector>
#include<climits>
using namespace std;

//LEETCODE 3876. Construct Uniform Parity Array II

//true if all even or all odd
//even-even = even, even-odd = odd, odd-odd = even, odd-even = odd
//the smallest odd can never be converted to even... so can nver return a completely even list
//even can be converted to odd as long as the smallest is odd
bool uniformArray(vector<int>& nums1) {
    int smallest = INT_MAX;
    bool even = false, odd = false;
    for(int num: nums1){
        smallest = min(num, smallest);
        if(num & 1){    //last bit set, ie number is odd
            odd = true;
        }
        else even = true;
    }
    if(even ^ odd) return true;         //either all even or all odd
    return smallest & 1;
}

