#include<vector>
using namespace std;


//reverse or rotate left by one
//we need to sort in an order, either increasing or decreasing
//starting from the smallest value, if we keep going to the end and circle back to the start
//keep going until we reach the same index, the array should be sorted, ie, every next element should be +1 from the last
//number of operations will be index if ascending
//possible operations are 
//reverse or rotate left
//notice that reverse => rotate left
//is the same as rotate right => reverse

int minOperations(vector<int>& nums) {
    int n = nums.size();
    if (n == 1)
        return 0;
    int minIndex = -1;
    for (int i = 0; i < n; ++i) {
        if (nums[i] == 0) {
            minIndex = i;
            break;
        }
    }

    int nxt = nums[(minIndex + 1) % n];
    bool asc = (nxt == 1);
    bool desc = (nxt == n - 1);
    if (!asc && !desc)
        return -1;

    if (asc) {
        int i = 0;
        while (i < n - 1) {
            int index = (i + minIndex) % n;
            if (nums[index] + 1 != nums[(index + 1) % n]) {
                return -1;
            }
            ++i;
        }
        return min(minIndex, n - minIndex + 2);;
    }

    int i = 1;
    while (i < n) {
        int index = (i + minIndex) % n; // start off with the largest
        if (nums[index] != 1 + nums[(index + 1) % n]) {
            return -1;
        }
        ++i;
    }
    return min(minIndex + 2, n - minIndex);;
}