#include <bits/stdc++.h>
#include <algorithm>
using namespace std;

class Solution{
public:

int bin_search(const vector<int>& arr, int a, int low, int high){
    //int low=0, high=arr.size()-1;
    while(low<=high){                       //not (arr[mid]!=a) because it will never terminate if the element is not preseent
        int mid=low+(high - low)/2;             //not (high+low)/2 because int overflow risk if low, high are huge
        if (arr[mid]==a) return mid;
        else if (a<arr[mid]){
            high=mid-1;
        }
        else{
            low=mid+1;
        }
    }
    return -1;      //not found!
}

int lbound(const vector<int>& nums, int target){
    int low=0, high=nums.size()-1;
    int mid;
    while(low<=high){
        mid=low+(high-low)/2;
        //int ans;
        if (nums[mid]>=target){
            high=mid-1;
        }
        else{
            low=mid+1;
        }
    }
    return low;
}

int ubound(const vector<int>& nums, int target){
    int low=0, high=nums.size()-1;
    int mid;
    while(low<=high){
        mid=low+(high-low)/2;
        if (nums[mid]>target){
            high=mid-1;
        }
        else{
            low=mid+1;
        }
    }
    return low;
}

int searchInsert(vector<int>& nums, int target){
    int low=0, high=nums.size()-1;
    while(low<=high){
        int mid=low+(high-low)/2;
        if (nums[mid]==target) return mid;
        else if(nums[mid]<target){
            low=mid+1;
        }
        else{high=mid-1;}
    }
    return low;
}

vector<int> FnC(const vector<int>& nums, int target){
    vector<int> fc(2, -1);
    int low=0, high=nums.size()-1;
    while(low<=high){
        int mid=low+(high-low)/2;
        if (nums[mid]==target){
            fill(fc.begin(), fc.end(), target);
            return fc;
        }
        else if(nums[mid]<target){
            low=mid+1;
        }
        else high=mid-1;
    }
    if(low>0) fc[0]=nums[low-1]; 
    if(low<nums.size()) fc[1]=nums[low];
    return fc;
}

vector<int> searchRange(vector<int>& nums, int target) {
    vector<int> range(2, -1);
    int l=lbound(nums, target); int u=ubound(nums, target);
    if (l < nums.size() && nums[l] == target) {             //Check existence of the element in the array
        range[0] = l;
        range[1] = u - 1;
    }
    return range;
}

int singleNonDuplicate(const vector<int>& nums){
    //if only one element is single and all others are in pairs, nums.size() will be odd
    int high=nums.size()-1;
    int low=0;
    if(nums.size() == 1) return nums[0]; 
    if(nums[1]!=nums[0])return nums[0];
    else if(nums[high]!=nums[high-1])return nums[high];
    while(low<=high){
        int mid=low+(high-low)/2;
        bool a, b;
        int hl=high-low;
        if(hl%4==0){
            a=nums[mid]==nums[mid+1];
            b=nums[mid]==nums[mid-1];
        }
        else{
            b=nums[mid]==nums[mid+1];
            a=nums[mid]==nums[mid-1]; 
        }
        if (a){
            low=mid+1;
            if((high-low)%2!=0)low-=1;
        }
        else if(b){
            high=mid-1;
            if((high-low)%2!=0)high+=1;
        }
        else{
            return nums[mid];
        }
    }
}
int single_Non_Duplicate(const vector<int>& nums) {
    if (nums.size() == 1)
        return nums[0];
    int low = 0, high = nums.size() - 1; int mid;
    while (low < high) {
        mid = low + (high - low) / 2;
        if (mid % 2 != 0)
            mid--;
        if (nums[mid + 1] == nums[mid]) {
            low = mid + 2;
        } else {
            high = mid;
        }
    }
    return nums[low];
}
int findmin(vector<int>& nums) {
    int low=0, high=nums.size()-1, ans;
    while(low<high){
        int mid=low+(high-low)/2;
        //check if right side is sorted
        if(nums[mid]<nums[high]){           //ie if right half is sorted
            high=mid;
        }
        else{
            low=mid+1;
        }
    }
    return nums[low];      
}

int findPeakElement(vector<int>& nums) {
    if(nums.size()==0){return -1;} 
    int low = 0, high = nums.size() - 1;
    if (high == 0 || (nums[high] > nums[high - 1])) {
        return high;
    } else if (nums[1] < nums[0]) {
        return 0;
    }
    high--;low++;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid - 1] < nums[mid] && nums[mid + 1] < nums[mid])
            return mid;
        if (nums[mid] < nums[mid + 1]) {
            low = mid + 1;
        } else {                        //also handles valleys!
            high = mid - 1;
        }
    }
    return -1;
}

int count_occurences(vector<int>& nums, int x){
    return ubound(nums, x) - lbound(nums, x);
}

int search(vector<int>& nums, int target) {
    int n=nums.size();
    int inflection=-1;
    
    //binary search for the point of inflection
    int low=0, high=n-1;
    while(low<=high){
        int mid=low+(high-low)/2;
        if(mid<n-1 && nums[mid]>nums[mid+1]){
            inflection = mid;     //The last point of the first sorted subarray
            break;
        }
        else if(nums[mid]<nums[0]){
            high=mid-1;
        }
        else{
            low=mid+1;
        }
    }

    if (inflection==-1){
        return(bin_search(nums, target, 0, n-1));
    }

    else if(target<nums[0]){
        return(bin_search(nums, target, inflection+1, n-1));
    }

    else{
        return(bin_search(nums, target, 0, inflection));
    }
}

//O(logn) best avg case, O(n/2) worst case
bool search2(vector<int>& nums, int target) {
    int n = nums.size();
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] == target)
            return 1;
        if (nums[mid] == nums[low] && nums[mid] == nums[high]) {
            high--;
            low++;
        }

        else if (nums[low] <= nums[mid]) {
            if (nums[low] <= target && target < nums[mid]) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        else {
            if (nums[high] >= target && nums[mid] < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
    }
    return 0;
}

//min in rotated sorted array with distinct
int findMin(vector<int>& nums) {
    int n = nums.size();
    int inflection = -1;

    // binary search for the point of inflection
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (mid < n - 1 && nums[mid] > nums[mid + 1]) {
            inflection = mid; // The last point of the first sorted subarray
            break;
        } else if (nums[mid] < nums[0]) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return nums[inflection+1];
}

//O(N), O(1)
int sqrt(int x){
    if(x<2) return x;
    int root=1;
    while((root+1)<=(x/(root+1))){
        root++;
    }
    return root;
}
//O(logN), O(1)
int sqrt1(int x){
    if(x<2) return x;
    int low=1, high=x/2, ans=0;
    while(low<=high){
        int mid=low+(high-low)/2;
        if(mid<=x/mid){
            ans=mid;
            low=mid+1;
        }
        else high=mid-1;
    }
    return ans;
}

//O(N), O(1)
int nth_root(int x, int n){
    if(x<2 || n==1) return x;
    int root=1;
    while(true){
        long long y=x/(pow(root+1, n-1));
        if(root+1<=y){
            root++;
        }
        else break;
    }
    return root;
}
//O(log N), O(1)
int nthroot(int x, int n){
    if(x<2 || n==1) return x;
    int low=1, high=x/2, ans=1;
    while(low<=high){
        int mid=low+(high-low)/2;
        long long y=x/pow(mid, n-1);
        if(mid>y) high=mid-1;
        else if(mid<=y){ 
            ans=mid;
            low=mid+1;
            
        }
    }
    return ans;
}

int minEatingSpeed(vector<int>& piles, int h) {
    int n=(int)piles.size();
    int largest_pile=INT_MIN;
    for(int bananas: piles){
        if (bananas>largest_pile) largest_pile=bananas;
    }
    if(h==n) return largest_pile;
    int low=1, high=largest_pile, k=1;
    while(low<=high){
        k=low+(high-low)/2;
        long long count=0;
        for(int i=0; i<n; ++i){
            count+=(piles[i]+k-1LL)/k;//(piles[i]/k+(bool)piles[i]%k);
        }
        if(count<=h) high=k-1;
        else{
            low=k+1;
        }
    }
    return low;
}

//quadratic
// int minDays(vector<int>& bloomDay, int m, int k) {
//     int n = bloomDay.size();
//     long long flowers = m * k; // m=nos of bouquets, k=flowers/bouquet
//     if (n < flowers)
//         return -1;
//     int max_days = 0;
//     for (int i : bloomDay) {
//         if (i > max_days)
//             max_days = i;
//     }
//     for (int day = 1; day <= max_days; ++day) {
//         int count = 0;
//         int bouquets_made = 0;
//         for (int j = 0; j < n; ++j) {
//             if (day >= bloomDay[j]) { // Flower blooms
//                 count++;
//                 if (count >= k) {
//                     bouquets_made++;
//                     count = 0;
//                 }
//             } else {
//                 count = 0;
//             }
//         }
//         if (bouquets_made >= m)
//             return day;
//     }
//     return -1;
// }
//O(N*log(max(bloomDay)))
int minDays(vector<int>& bloomDay, int m, int k) {
    int n = bloomDay.size();
    long long flowers = 1LL * m * k; // m=nos of bouquets, k=flowers/bouquet
    if (n < flowers)
        return -1;
    int max_days = *max_element(bloomDay.begin(), bloomDay.end());
    int low = *min_element(bloomDay.begin(), bloomDay.end()), high = max_days; // limits of days
    while (low <= high) {
        int day = low + (high - low) / 2;
        int count = 0, bouquets_made = 0;
        for (int j = 0; j < n; ++j) {
            if (day >= bloomDay[j]) { // Flower blooms
                count++;
                if (count >= k) {
                    bouquets_made++;
                    count = 0;
                }
            } else {
                count = 0;
            }
        }
        if (bouquets_made >= m) {
            high = day - 1;
        } else {
            low = day + 1;
        }
    }
    return low;
}


//Helper for smallestDivisor
int isGreater(vector<int>& nums, int threshold, int divisor) {
    int result = 0;
    for (int i : nums) {
        result+=(divisor-1+i)/divisor;
    }
    if (result <= threshold) {
        return 0;
    } else {
        return 1;
    }
}
// O(Nlog(max_num))
int smallestDivisor(vector<int>& nums, int threshold) {
    int n = nums.size();
    int max_num = *max_element(nums.begin(), nums.end());
    int low = 1, high = max_num;
    while (low <= high) {
        int divisor = low + (high - low) / 2;
        if (!isGreater(nums, threshold, divisor)) {
            high = divisor - 1;
        } else {
            low = divisor + 1;
        }
    }
    return low;
}

int shipWithinDays(vector<int>& weights, int days) {
    int n=weights.size();
    int max_weight=*max_element(weights.begin(), weights.end());
    long long total_weight=0LL;
    for(int weight: weights) total_weight+=weight;
    int low=max_weight, high=total_weight;
    while(low<=high){
        int capacity=low+(high-low)/2;
        int loaded=0; int days_needed=1;
        for(int weight: weights){
            if(loaded+weight>capacity){
                days_needed++;
                loaded=0;
            }
            loaded+=weight;
        }
        
        if(days_needed<=days){
            high=capacity-1;
        }
        else{
            low=capacity+1;
        }
    }
    return low;
}

//O(N)
int findKthPositive(vector<int>& arr, int k) {
    int i=1, j=0, t=0;   //j is for arr
    while (true){
        if(j<arr.size() && i==arr[j]){
            j++;
        }
        else{
            t++;
            if(t==k) return i;
        }
        ++i;
    }
}
//O(logN)
int findKthPos(vector<int>& arr, int k){
    int n=arr.size();
    if(k>arr[n-1] - n) return n+k;
    int low=1, high=arr[n-1]+k;
    while(low<=high){

    }
}

int aggressiveCows(vector<int>& stalls, int cows){
    int n=stalls.size();
    int max_stall=*max_element(stalls.begin(), stalls.end());
    int min_stall=*min_element(stalls.begin(), stalls.end());
    sort(stalls.begin(), stalls.end());
    int low=1, high=max_stall-min_stall;
    while(low<=high){
        int D=low+(high-low)/2; int placed=1;
        int last_placed=stalls[0];
        for(int i=0; i<n-1; ++i){
            if(stalls[i]-last_placed>=D){
                placed++; last_placed=stalls[i];
            }
        }
        if(placed>=cows){
            low=D+1;
        }
        else{
            high=D-1;
        }
    }
    return high;
}

int bookAllocation(vector<int>& books, int m){
    int n=books.size();     // no of books
    if(m>n) return -1;      // students greater than available books
    int max_pages= *max_element(books.begin(), books.end());
    long long total_pages=0LL;
    for(int book: books) total_pages+=book;
    int low=max_pages;
    long long high=total_pages;
    while(low<=high){
        long long pages=low+(high-low)/2;
        int students=1; int current_pages=0;
        for(int i=0; i<n; ++i){
            if(current_pages+books[i]<=pages){
                current_pages+=books[i];
            }
            else{
                students++; current_pages=books[i];
            }
        }
        if(students>m){
            low=pages+1;
        }
        else{
            high=pages-1;
        }
    }
    return low;
}

int splitArray(vector<int>& nums, int k) {
    int n = nums.size();
    int low = *max_element(nums.begin(), nums.end());
    long long high = 0LL;
    for (int x : nums)
        high += x;
    while (low <= high) {
        long long max_sum = low + (high - low) / 2;
        long long current_sum = 0LL;
        int subarrays = 1;
        for (int i = 0; i < n; ++i) {
            if (current_sum + nums[i] <= max_sum) {
                current_sum += nums[i];
            }
            else {
                current_sum = nums[i];
                subarrays++;
            }
        }
        if (subarrays > k) {
            low = max_sum + 1;
        } else {
            high = max_sum - 1;
        }
    }
    return low;
}

int painters_parition(vector<int>& arr, int k){
    int n=arr.size();
    int low=*max_element(arr.begin(), arr.end());
    long long high=0LL;
    for(int board: arr) high+=board;
    while(low<=high){
        long long time=low+(high-low)/2;
        int painters_needed=1; long long current_boards=0LL;
        for(int i=0; i<n; ++i){
            if(current_boards+arr[i]<=time){
                current_boards+=arr[i];
            }
            else{
                painters_needed++;
                current_boards=arr[i];
            }
        }
        if(painters_needed<=k){
            high=time-1;
        }
        else{
            low=time+1;
        }
    }
    return low;
}

double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
    int m=nums1.size(), n=nums2.size();
    int total=m+n;
    int p1=0, p2=0;
}

//O(nlogm)
//Helper function- O(logm)
int pos_1st_one(vector<int>& nums){
    int n=nums.size();
    int low=0, high=n-1; int ans=-1;
    while(low<=high){
        int mid=low+(high-low)/2;
        if(nums[mid]==1){
            high=mid-1;
            ans=mid;
        }
        else{
            low=mid+1;
        }
    }
    return ans;
}
int row_with_Max1s(vector<vector<int>>& grid){
    int n=grid.size(); int m = grid[0].size();
    int max_pos=m, max_row=-1;
    for(int i=0; i<n; ++i){
        int pos=pos_1st_one(grid[i]);
        if(pos!=-1 && pos<max_pos){
            max_pos=pos;
            max_row=i;
        }
    }
    return max_pos;
}
//O(n+m), top right pointer
int row_with_Max1s_optimal(vector<vector<int>>& grid){
    int n=grid.size(); int m=grid[0].size();
    int row=0, column=m-1;
    int max_row=-1;
    while(row<n && column>=0){
        if(grid[row][column]==1){
            max_row=row;
            column--;
        }
        else{
            row++;
        }
    }
    return max_row;
}

//O(log(m*n))
bool searchMatrix(vector<vector<int>>& matrix, int target) {
    int m = matrix.size();
    int n = matrix[0].size();
    int high = m * n - 1;
    int low = 0;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int row = mid / n;
        int col = mid % n;
        if (matrix[row][col] == target) {
            cout << mid;
            return 1;
        }
        if (matrix[row][col] > target)
            high = mid - 1;
        else
            low = mid + 1;
    }
    return 0;
}



};


int main(){
    vector<vector<int>> b;
    vector<int> a={4,5,61,66,67,2,3};
    b = {{1,3,5,7}, {10,11,16,20}, {23,30,34,60}};
    Solution sol;
    cout<<sol.search(a, 1);
}