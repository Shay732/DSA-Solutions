#include <iostream>
#include <vector>
using namespace std;

// Leetcode 3483. Unique 3-Digit Even Numbers

// int totalNumbers(vector<int>& digits){
//     int n = digits.size();
//     //last position can only be occupied by an even number
//     int evenDigits = 0, zeroes = 0;
//     int distinctEven = 0, distinct = 0;
//     vector<int> digitCount(10, 0);
//     for(int digit: digits){
//         if((digit & 1) == 0){
//             evenDigits++;
//         }
//         if(digit == 0) zeroes++;
//         digitCount[digit]++;
//         if(digitCount[digit] == 1){
//             if((digit & 1 == 0)) distinctEven++;
//             else distinct++;
//         }
//     }

//     //int evenPermutations = (n-zeroes-1)*(n-2)*evenDigits;
//     //evenPermutations has counted duplicates
// }

int totalnumbers(vector<int> &digits)
{
    int n = digits.size();
    vector<int> freq(10, 0);
    for (int digit : digits)
    {
        freq[digit]++;
    }
    // Loop through all possible even numbers
    int total = 0;
    for (int i = 100; i <= 998; i += 2)
    {
        int num = i;
        vector<int> reqFreq(10, 0);
        for (int j = 0; j < 3; ++j)
        {
            reqFreq[num % 10]++;
            num /= 10;
        }
        bool valid = true;
        for (int j = 0; j < 10; ++j)
        {
            if (freq[j] < reqFreq[j])
            {
                valid = false;
                break;
            }
        }
        if (valid)
            total++;
    }
    return total;
}

int main()
{
    vector<int> d = {1,2,3,4};
    cout << totalnumbers(d);
}