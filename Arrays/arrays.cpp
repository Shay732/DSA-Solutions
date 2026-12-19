#include <bits/stdc++.h>
using namespace std;

int rd(int arr[], int n){
    int a = 0;

    for (int i = 1; i < n; i++) {
        if (arr[i] != arr[a]) {
            a++;
            arr[a] = arr[i];
        }
    }

    return a + 1;
}
void swap(int& a, int& b){
    int temp=a;
    a=b; b=temp;
}
int power(int base, int exp) {
    int result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) result *= base;
        base *= base;
        exp /= 2;
    }
    return result;
}
vector<int> ss(int n){
    vector<int> result;

    while (n > 0) {
        result.push_back(n % 10);
        n /= 10;
    }

    reverse(result.begin(), result.end());  // fix order
    return result;
}

class Solution {
public:

bool check(vector<int>& nums) {
    int count=0; int a=0;
    for(int i=1; i<nums.size(); i++){
        if (nums[i]<nums[i-1]){
            if(nums[i-1]<nums[a])a=i-1; //smallest encountered

            //cout<<nums[i]<<' '<<i<<endl;
            count++;
            // cout<<"a "<<a<<" count "<<count<<endl;
            // cout<<count;
        }
        if ((count==1 && nums[i]>nums[a])||(count>1)){
            //cout<<"YESSS";
            return 0;
        }
    }
    return 1;
}

vector<int> twoSum(vector<int>& nums, int target) {
    vector<int> sol(2);
    int n= nums.size();
    //USING HASHING:
    unordered_map<int, int> m;
    // for(int i=0; i<n; i++){
    //     int x=nums[i];
    //     cout<<x<<" mx "<<m[x]<<' '<<target-x<<' '<<m[target-x]<<endl;
    //     if (m[target-x]>0){
    //         cout<<"yep?"<<endl;
    //         return {i, m[target-x]-1};
    //     }
    //     m[x]=i+1;
    // }
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        if (m.find(target - x) != m.end()) {
            return {m[target - x], i};
        }
        m[x] = i;
    }

    //O(N^2) TIME COMPLEXITY:
    // for(int i=0; i<n-1; i++){
    //     for(int j=i+1; j<n; j++){
    //         if (nums[j]+nums[i]==target){
    //             return {i, j};//sol[0]=i; sol[1]=j; return sol;
    //         }
    //     }
    // }
}

void sortColors(vector<int>& nums) {
    int n=nums.size(), z=0, o=0, t=0;
    for(int i=0; i<n; i++){
        if (nums[i]==0) z+=1;
        else if(nums[i]==1) o+=1;
        else if(nums[i]==2) t+=1;
    }
    for (int j=0; j<n; j++){
        if (j<z) nums[j]=0;
        else if (j<o+z) nums[j]=1;
        else if (j<t+z+o) nums[j]=2;
    }
    cout<<z<<' '<<o<<' '<<t<<endl;
}

void sortcolors(vector<int>& nums){
    int n=nums.size();
    int low=0, mid=0, high=n-1;
    while(mid<=(high)){
        if(nums[mid]==0){
            swap(nums[mid], nums[low]);
            low ++;
            mid++;
        }
        else if(nums[mid]==1){
            mid++;
        }
        else if(nums[mid]==2){
            swap(nums[mid], nums[high]);
            high--;
        }
        
    }
}

vector<vector<int>> generate(int numRows){      //Pascal's triangle
    vector<vector<int>> result;
    if (numRows>=1){
        result.push_back({1});
    }
    if (numRows>1){
        result.push_back({1, 1});
        for (int i=3; i<=numRows; i++){            //i is the row number => i-1 is the element index of that row
            result.push_back({1});
            for (int j=0; j<i-2; j++){
                result[i-1].push_back(result[i-2][j]+result[i-2][j+1]);
            }
            result[i-1].push_back(1);
        }
    }
    return result;
}

//O(n), O(1)
void moveZeroes(vector<int>& nums) {
    int n= nums.size();
    int z=0;
    for(int i=0; i<n; ++i){
        if(nums[i]==0) z++;
        else{
            nums[i-z]=nums[i];
        }
    }
    for(int j=n-1; j>=n-z; --j){
        nums[j]=0;
    }
}
//same complexity(canonical)
void movezeroes(vector<int>& nums){
    int j=-1;
    for(int i=0; i<nums.size(); ++i){
        if (nums[i]==0) j=i; break;
    }
    if(j==-1) return;

    for(int k=j+1; k<nums.size(); ++k){
        if(nums[k]!=0){
            swap(nums[j], nums[k]);
            j++;
        }
    }
}

//O(N), O(1)
int majorityElement(vector<int>& nums) {
    int counted=nums[0]; int count=1; int n=nums.size();
    for (int i=1; i<n; ++i){
        if (nums[i]==counted) count++;
        else if(count==0){
            counted=nums[i]; count=1;
        }
        else count--;
    }
    return counted;
}
//O(N), O(N) worst case, better avg space complexity than hash
int majority_element(vector<int>& nums){
    int n=nums.size(); int a=nums[0];
    vector<int> majority={a}; 
    for(int i=1; i<n; ++i){
        if(majority.size()==0 || majority[majority.size()-1]==nums[i]){majority.push_back(nums[i]);}
        if(nums[i]!=majority[majority.size()-1]){
            majority.pop_back();
        }
    }
    return majority[0];
}

int maxProfit(vector<int>& prices) {
    //if lower, mmove both low and high, else, move only high after noting the profit
    int profit=0; int n=prices.size(); int high=0, low=0;
    for (int i=1; i<n; ++i){
        if (prices[i]<=prices[low]){
            high=i; low=i;
        }
        else{
            if(prices[i]-prices[low]>profit){ 
                profit=prices[i]-prices[low];
            }
            high=i;
        }
    }
    //int a=prices[high]-prices[low];
    return profit;
}

//O(N*A), space: O(1)
void RightRotateArray(vector<int>& nums, int k=1){
    int n=nums.size(); int a=k;
    a=k%n;
    for(int j=0; j<a; ++j){ 
        int last=nums[n-1];
        for (int i=n-1; i>=1; --i){
            nums[i]=nums[i-1];
        }
        nums[0]=last;
    }
}
// O(n), O(1)
void rotateright(vector<int>& nums, int k=1){
    int n=nums.size(); int a=k%n;
    reverse(nums.begin(), nums.end());
    reverse(nums.begin(), nums.begin()+a);
    reverse(nums.begin()+a, nums.end());
}
//Another soln exists where you store fist k/n-k and shift others O(n), O(k)
void rotate(vector<int>& nums, int k) {

    int n = nums.size();
    k = k % n;
    vector<int> temp(k);
    for(int i=0; i<k; i++){
        temp[i]=nums[i];
    }
    for (int j=0; j<n; j++){
        if(j>=nums.size()-k){
            nums[j]=temp[j-n+k];
        }
        else{
            nums[j]=nums[j+k];
        }
    }
}

//O(n^2), O(1)
int longestSubarray_Positive(vector<int> nums, int k){
    int n=nums.size(); 
    if(n==0){return 0;}
    int max_length=0;
    for(int i=0; i<n; ++i){
        if(nums[i]>k) continue;
        int j=i; int sum=0;
        while(sum<k && j<n){
            sum+=nums[j];
            if(sum==k) max_length = max(max_length, j - i + 1);// cout<<j<<" "<<i<<endl;
            j++;
        }
    }
    //return lengths.empty() ? 0: *max_element(lengths.begin(), lengths.end());
    return max_length;
}
//O(n), O(1)
int longest_subarray_positive(vector<int> nums, int k){
    int n=nums.size();
    int i=0, j=0;
    int sum=0, maxlen=0;
    while (j<n){
        sum+=nums[j];
        while(sum>=k){
            if(sum==k) maxlen=max(maxlen, j-i+1);
            sum-=nums[i];
            i+=1;
        }
        j+=1;
    }
    return maxlen;
}

int longestSubarray(vector<int> nums, int k){
    int n=nums.size(); 
    if(n==0){return 0;}
    int max_length=0;
    for(int i=0; i<n; ++i){
        int j=i; int sum=0;
        while(j<n){
            sum+=nums[j];
            if(sum==k) max_length = max(max_length, j - i + 1);// cout<<j<<" "<<i<<endl;
            j++;
        }
    }
    //return lengths.empty() ? 0: *max_element(lengths.begin(), lengths.end());
    return max_length;
}


//O(N), O(N)
vector<int> rearrange_signwise(const vector<int>& nums){
    int n=nums.size(); 
    vector<int> result(n);
    int pos=0, neg=0;
    for(int i=0; i<n; ++i){
        int value=nums[i];
        if(value>0){
            pos++;
            int a=pos-1;
            result[2*a]=value;
        }
        else if(value<0){
            neg++;
            int a=neg-1;
            result[2*a+1]=value;
        }
        else return {};
    }
    return result;
}

int maxSubArray(vector<int>& nums) {
    int n=nums.size();
    int max_sum=0, current_sum=0; int lastneg=-1, neg=-1;
    for(int i=0; i<n; ++i){
        current_sum+=nums[i];
        if(nums[i]<0 && lastneg==-1){
            lastneg=i; current_sum=0;
        }
        else if (nums[i]<0){
            neg=i;
            int x=max_sum+nums[lastneg]+current_sum-nums[neg];
            max_sum=max({x, max_sum, current_sum-nums[neg]});
            //if(x>max_sum) max_sum=current_sum-nums[neg];
            current_sum=0;
            lastneg=neg;  //neg is the index of the current negative
        }
        else if(lastneg==-1) max_sum=current_sum;
    }
    if(neg==-1 && lastneg!=-1){
        return max({current_sum, max_sum, max_sum+current_sum+nums[lastneg]});
    }
    return max_sum;
}
int max_subarray(vector<int>& nums){
    int n = nums.size();
    int maxsum = nums[0], lastmax=nums[0];
    for (int i = 1; i < n; ++i) {
        if (maxsum < 0 && nums[i]>maxsum) {
            maxsum = nums[i];
        } else {
            lastmax=max(lastmax, maxsum);
            maxsum += nums[i];
        }
    }
    return max(lastmax, maxsum);
}


vector<int> leaders(vector<int>& nums){
    int n=nums.size(); int maxx=nums[n-1];
    vector<int> leaders; leaders.push_back(maxx);
    for (int i=n-2; i>=0; --i){
        if(nums[i]>maxx){
            maxx=nums[i];
            leaders.push_back(maxx);
        }
    }
    reverse(leaders.begin(), leaders.end());
    return leaders;
}


int longestConsecutive(vector<int>& nums) {
    int n = (int)nums.size();
    if (n == 0)
        return 0;
    unordered_set<int> m;
    for (int i : nums)
        m.insert(i);
    int maxcnt = 1;
    for (int i : m) {
        int cnt = 1;
        int j = i;
        if (m.find(i - 1) == m.end()) {
            while (m.find(j + 1) != m.end()) {
                cnt += 1;
                j++;
            }
        }
        maxcnt = max(maxcnt, cnt);
    }
    return maxcnt;
}

bool desc(vector<int>& nums, int a) {
    int n = nums.size();
    for (int i = a + 1; i < n; ++i) {
        if (nums[i] > nums[i - 1]) {
            return 0;
            break;
        }
    }
    return 1;
}
void next_Permutation(vector<int>& nums, int a) {
    int n = nums.size();
    if (n == 1)
        return;
    if (desc(nums, a)) {
        if (a > 0) {
            next_Permutation(nums, a - 1);
        } else {
            reverse(nums.begin(), nums.end());
        }
    } else {
        int ele = nums[a];
        int next_largest = INT_MAX;
        int NI;
        for (int i = a + 1; i < n; ++i) {
            if (nums[i] > ele && nums[i] <= next_largest) {
                next_largest = nums[i];
                NI = i;
            }
        }
        // CHANGED: just swap nums[a] and nums[NI], no shifting needed
        swap(nums[a], nums[NI]);
        // CHANGED: reverse the suffix after a to make it ascending
        reverse(nums.begin() + a + 1, nums.end());
    }
}
void nextPermutation(vector<int>& nums) {
    int n = nums.size();
    next_Permutation(nums, n - 2);
}
//NON RECURSIVE O(1) space
void nextPermutation1(vector<int>& nums) {
    int i = nums.size() - 2;

    while (i >= 0 && nums[i] >= nums[i + 1]) i--;

    if (i >= 0) {
        int j = nums.size() - 1;
        while (nums[j] <= nums[i]) j--;
        swap(nums[i], nums[j]);
    }

    reverse(nums.begin() + i + 1, nums.end());
}

//O(M*N), O(M+N)
void setZeroes(vector<vector<int>>& matrix) {
    int m=matrix.size();
    unordered_set<int> mm, nn;
    for (int i=0; i<m; ++i){
        int n=matrix[i].size();
        for(int j=0; j<n; ++j){
            if(matrix[i][j]==0){
                mm.insert(i);
                nn.insert(j);
            }
            // if(mm.find(i)!= mm.end()){
            //     matrix[i][j]=0;
            // }
        }
    }
    for(int i: mm){
        int n=matrix[i].size();
        for(int j=0; j<n; ++j){
            matrix[i][j]=0;
        }
    }
    m=matrix.size();
    for(int i=0; i<m; ++i){
        int n=matrix[i].size();
        for(int j:nn){
            matrix[i][j]=0;
        }
    }
}
//O(M*N), O(1)
void setZeroes2(vector<vector<int>>& matrix) {
    const int m = matrix.size();
    bool firstrow = 0, firstcolumn = 0;
    const int n = matrix[0].size();
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (matrix[i][j] == 0) {
                if (i == 0)
                    firstrow = 1;
                if (j == 0)
                    firstcolumn = 1;
                matrix[0][j] = 0;
                matrix[i][0] = 0;
            }
        }
    }

    // Every element(apart from the first row and column) for which the
    // first member of its colum/row is -1 is se tto 0
    for (int i = 1; i < m; ++i) {
        for (int j = 1; j < n; ++j) {
            if (matrix[i][0] == 0 || matrix[0][j] == 0)
                matrix[i][j] = 0;
        }
    }

    // If first row/column had a zero, that row/column is set to zero.
    if (firstrow) {
        for (int j = 0; j < n; ++j)
            matrix[0][j] = 0;
    }
    if (firstcolumn) {
        for (int i = 0; i < m; ++i)
            matrix[i][0] = 0;
    }
}

vector<int> uni(const vector<int>& arr1, const vector<int>& arr2){
    int n=arr1.size(), m=arr2.size();
    int i=0, j=0;
    vector<int> result;
    while(i<n && j<m){
        if(arr1[i]<arr2[j]){
            if(result.empty() || result.back()!= arr1[i]) result.push_back(arr1[i]);
            i++;
        }
        else if(arr1[i]==arr2[j]){
            if(result.empty() || result.back()!= arr1[i]) result.push_back(arr1[i]);
            i++; j++;
        }
        else{
            if(result.empty() || result.back()!= arr2[j]) result.push_back(arr2[j]);
            j++;
        }
    }
    while(i<n){
        if(result.empty() || result.back()!= arr1[i]) result.push_back(arr1[i]);
        i++;
    }
    while(j<m){
        if(result.empty() || result.back()!= arr2[j]) result.push_back(arr2[j]);
        j++;
    }
    return result;
}

int missing(vector<int> nums){
    int n=nums.size();
    int sum=((1+n)*(2+n))/2;
    int currentsum=0;
    for(int i: nums){
        currentsum+=i;
    }
    return sum-currentsum;
}
//Another solution returns (xor of all elements in the array(size n))^(xor of all elements in [1, n+1])

int findMaxConsecutiveOnes(vector<int>& nums) {
    int n=nums.size();
    int max_ones=0, ones=0;
    for (int i=0; i<n; ++i){
        if (nums[i]==1) ones++;
        else{
            max_ones=max(ones, max_ones);
            ones=0;
        }
    }
    return(max(ones, max_ones));
}

int zerosum(vector<int>& nums){
    int n=nums.size();
    int maxlen=0, sum=0; unordered_map<int, int> mp;
    for(int i=0; i<n; ++i){
        sum+=nums[i];
        if (sum==0){
            maxlen=i+1;
        }
        else if(mp.find(sum)!=mp.end()){             //if sum is in mp
            maxlen=max(maxlen, i-mp[sum]);
        }
        else{
            mp[sum]=i;
        }
    }
    return maxlen;
}

//O(n*m), O(n*m)
void rotatematrix1(vector<vector<int>>& matrix){
    const int m=(int)matrix.size(), n=(int)matrix[0].size();
    vector<vector<int>> temp(n, vector<int>(m));
    for(int i=0; i<m; ++i){
        for(int j=0; j<n; ++j){
            temp[j][m-i-1]=matrix[i][j];
        }
    }
    matrix=temp;
}
//O(n), O(1) Only for n*n matrices, transpose then reverse each row
void rotatematrix(vector<vector<int>>& matrix){
    int n=matrix.size();
    //Transpose
    for(int i=0; i<n; ++i)
    for(int j=i+1; j<n; ++j)
        swap(matrix[i][j], matrix[j][i]);

    for(vector<int>& i: matrix){
        reverse(i.begin(), i.end());
    }
}

vector<int> spiralOrder(vector<vector<int>>& matrix) {
    int m = matrix.size();
    int n = matrix[0].size();
    vector<int> result;
    if (m == 1) {
        for (int h = 0; h < n; h++)
            result.push_back(matrix[0][h]);
        return result;
    } else if (n == 1) {
        for (int r = 0; r < m; r++) {
            result.push_back(matrix[r][0]);
        }
        return result;
    }

    int a = 0, c = m - 1, b = n - 1, d = 0;
    while ((a < c || d < b) && result.size() <= m * n) {
        // cout << a << " " << b << " " << c << " " << d << endl;
        for (int i = d; i <= b; ++i) {
            //cout << matrix[a][i] << " ";
            if (result.size() <= m * n)
                result.push_back(matrix[a][i]);
            else
                break;
        }
        a++;

        for (int j = a; j <= c; ++j) {
            //cout << matrix[j][b] << " ";
            if (result.size() <= m * n)
                result.push_back(matrix[j][b]);
            else
                break;
        }
        b--;

        for (int k = b; k >= d; --k) {
           // cout << matrix[c][k] << " ";
            if (result.size() <= m * n)
                result.push_back(matrix[c][k]);
            else
                break;
        }
        c--;

        // cout << c << " " << a << endl;
        for (int l = c; l >= a; --l) {
            //cout << matrix[l][d] << " ";
            if (result.size() <= m * n)
                result.push_back(matrix[l][d]);
            else
                break;
        }
        d++;
    }

    if (a == b && b == c && c == d && a <= m && a <= n)
        result.push_back(matrix[a][a]);

    while (result.size() > m * n)
        result.pop_back();
    return result;
}


int subarraySum(vector<int>& nums, int k) {
    int n = nums.size(); int count=0;
    unordered_map<int, int> MAP;        //sum: index
    MAP[0]=1;
    long long sum=nums[0];
    for(int i=0; i<n; ++i){
        sum+=nums[i];
        if(MAP.find(k-sum)!=MAP.end()) count+=MAP[k-sum];
        MAP[sum]++;
        // if(MAP.find(sum)==MAP.end())
    }
    return count;
}

vector<vector<int>> threeSum1(vector<int>& nums){
    int n=nums.size();
    if(n<3) return {{}};
    vector<vector<int>> result;
    for(int i=0; i<n; ++i){
        for(int j=0; j<n; ++j){
            if(i!=j){
                int twosum=nums[i]+nums[j];
                for(int k=0; k<n; k++){
                    if(twosum+nums[k]==0 && k!=i && k!=j){
                        vector<int> temp={nums[i], nums[j], nums[k]};
                        result.push_back(temp);
                    }
                }
            }
        }
    }
    set<vector<pair<int,int>>> seen;
    vector<vector<int>> unique;

    for (auto &arr : result) {
        map<int,int> freq;
        for (int x : arr) freq[x]++;

        vector<pair<int,int>> key(freq.begin(), freq.end());

        if (seen.insert(key).second) {
            unique.push_back(arr);
        }
    }
    return unique;
}
vector<vector<int>> threeSum(vector<int>& nums){
        int n = nums.size();
        if (n < 3)
            return {{}};
        vector<vector<int>> result;
        sort(nums.begin(), nums.end());
        // int small = 0, large = n - 1, third;
        // while (small < large) {
        //     int twosum = nums[small] + nums[large];
        //     if (twosum > 0) {
        //         third = small + 1;
        //         int threesum = twosum + nums[third];
        //         do {
        //             if (threesum == 0) {
        //                 vector<int> triplet = {nums[small], nums[large],
        //                                        nums[third]};
        //                 result.push_back(triplet);
        //                 break;
        //             }
        //             threesum -= nums[third];
        //             third++;
        //             if (third >= large) break;
        //             threesum += nums[third];
        //         } while (threesum <= 0 && third < large);
        //         large--;
        //     } else if (twosum == 0) {
        //         third = small + 1;
        //         int threesum = twosum + nums[third];
        //         do {
        //             if (threesum == 0) {
        //                 vector<int> triplet = {nums[small], nums[large],
        //                                        nums[third]};
        //                 result.push_back(triplet);
        //                 break;
        //             }
        //             threesum -= nums[third];
        //             third++;
        //             if (third >= large) break;
        //             threesum += nums[third];
        //         } while (threesum <= 0 && third < large);
        //         if ((nums[small] + nums[large] + nums[large - 1]) < 0)
        //             small++;
        //         else
        //             large--;
        //     } else {
        //         third = large - 1;
        //         int threesum = twosum + nums[third];
        //         do {
        //             if (threesum == 0) {
        //                 vector<int> triplet = {nums[small], nums[large],
        //                                        nums[third]};
        //                 result.push_back(triplet);
        //                 break;
        //             }
        //             threesum -= nums[third];
        //             third--;
        //             if(third<small) break;
        //             threesum += nums[third];
        //         } while (threesum >= 0 && third > small);
        //         small++;
        //     }
        // }
        for(int i=0; i<n-2; ++i){
            int small=i+1, large=n-1;
            int threesum=nums[small]+nums[large]+nums[i];
            while(small<large){ 
                if(threesum==0){
                    result.push_back({nums[i], nums[small], nums[large]});
                    small++; large--;
                    threesum = nums[i] + nums[small] + nums[large];
                }
                else if(threesum>0){
                    threesum-=nums[large];
                    large--;
                    threesum+=nums[large];
                }
                else{
                    threesum-=nums[small];
                    small++;
                    threesum+=nums[small];
                }

            }
        }
        set<vector<pair<int, int>>> seen;
        vector<vector<int>> unique;
        for (auto& arr : result) {
            map<int, int> freq;
            for (int x : arr)
                freq[x]++;

            vector<pair<int, int>> key(freq.begin(), freq.end());

            if (seen.insert(key).second) {
                unique.push_back(arr);
            }
        }
        return unique;
    }

//O(n), O(n)
vector<int> majorityElement2(vector<int>& nums){
    int n=nums.size();
    int nn=n/3;
    vector<int> maj_ele;
    unordered_map<int, int> umap;
    for(int i: nums){
        umap[i]++;
    }
    for (auto it = umap.begin(); it != umap.end(); ++it) {
        cout<<it->first<<" "<<it->second<<endl;
        if(it->second > nn) maj_ele.push_back(it->first);
    }
    return maj_ele;
}
//O(N), O(1)
vector<int> majority_element2(vector<int>& nums){
    int n = nums.size();
    int nn = n / 3; vector<int> result;
    int counted1, counted2, c1=0, c2=0;
    for(int i: nums){
        if(i==counted1) c1++;
        else if(i==counted2) c2++;
        else if(c1==0) {counted1=i; c1=1;}
        else if(c2==0) {counted2=i; c2=1;}
        else{c1--; c2--;}
    }
    c1=0; c2=0;
    for(int i: nums){
        if(i==counted1) c1++;
        else if(i==counted2) c2++;
    }

    if(c1>nn) result.push_back(counted1);
    if(c2>nn) result.push_back(counted2);
    return result;
}

vector<int> merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    int first=0, second=0;
    int last=m-1;
    while(first<(m+n) && second<n){
        if(nums1[first]>nums2[second]){
            for(int i=last; i>=first; --i){
                nums1[i+1]=nums1[i];
            }
            nums1[first]=nums2[second];
            second ++; last ++; 
        }
        first++;
    }    
    while(second<n){
        last++;
        nums1[last]=nums2[second];
        second++;
    }    
    return nums1;
}

vector<int> find_missing_repeating(const vector<int>& nums){
    int n=nums.size();
    int sum=n*(n+1)/2; int sq_sum=n*(n+1)*(2*n+1)/6;
    int actual_sum=0; int asq_sum=0;
    vector<int> result;
    for(int i: nums){
        actual_sum+=i;
        asq_sum+=i*i;
    }
    int k=sum-actual_sum;       //B-A
    int sk=sq_sum-asq_sum;      //B^2-A^2=(A+B)*(B-A)
    int x=sk/k;                 //A+B
    int b=(k+x)/2;
    int a=b-k;
    result.push_back(a); result.push_back(b);
    return result;
}

//O(N^2), O(1)
int number_of_inversions(vector<int>& nums){
    int count=0; int n=nums.size();
    for(int i=0; i<n; ++i){
        for(int j=i+1; j<n; ++j){
            if(nums[i]> nums[j]) count++;
        }
    }
    return count;
}
//O(nlogn), O(n)
int num_of_inversions(vector<int>& nums){
    vector<int> arr=nums;
    int n=nums.size();
    sort(arr.begin(), arr.end());
    unordered_map<int, int> m;
    for(int i=0; i<n; ++i){
        m[arr[i]]=i;
    }

    int count=0;
    for(int j=0; j<n; ++j){
        if(m[nums[j]]>j) count+=m[nums[j]]-j;
    }
    return count;
}


//O(N), O(1)
int maxProduct(vector<int>& nums) {
    int n = nums.size();
    int max_product = INT_MIN;
    int prefix=1, suffix=1;
    for(int i=0; i<n; ++i){
        if(prefix==0) prefix=1;
        if(suffix==0) suffix=1;
        prefix*=nums[i];
        suffix*=nums[n-1-i];
        max_product=max(max_product, max(prefix, suffix));
    }
    return max_product;
}  

//O(N^2), O(N)
int reversePairs1(vector<int>& nums){
    int n=nums.size(); int count=0;
    for(int i=0; i<n; ++i){
        for(int j=i; j<n; ++j){
            if(i<j && nums[i]>2*nums[j]) count++;
        }
    }
    return count;
}
int reversePairs(vector<int>& nums){


    int n = nums.size();
    long long p1 = 0LL, p2 = 0LL;
    int low = 0, high = n - 1;
    bool p1turn = true;
    while (low <= high) {
        if (p1turn) {
            if (nums[low] > nums[high]) {
                p1 += nums[low];
                low++;
            } else {
                p1 += nums[high];
                high--;
            }
        } else {
            if (nums[low] > nums[high]) {
                p2 += nums[low];
                low++;
            } else {
                p2 += nums[high];
                high--;
            }
        }
        p1turn=1-p1turn;
    }
    cout<<p1<<" "<<p2<<endl;
    if (p1 >= p2)
        return true;
    else
        return false;
}


};



int main(){
    Solution sol;
    vector<int> a={1,2,3,2,5};          //6
    vector<int> b={3,4,5,1,12,14,13};   //15,   1,3,4,5,12,13,14
    vector<int> c={29,30,31,32,33,34,35,36,37};     //297
    return 0;
}