#include <bits/stdc++.h>
using namespace std;

class solution{
public:

//O(n), O(n) Multiply x n times
double mypow2(double x, int n){
    if(n==0) return 1;
    double ans = mypow2(x, n-1);
    return x*ans;
}
//O(log n), O(log n)    x^n = x^(n/2) * x^(n/2) * a where a == 1 for even n, x for odd
double myPow(double x, long long n) {       //Long long n because n will overflow at n = -n otherwise
    if(n < 0){          //handle negative powers
        x = 1/x;
        n = -n;
    }

    if(n == 0){         //base case
        return 1.0;
    }

    double half = myPow(x, n/2);

    return n & 1? half * half * x: half * half;
}

//O(n)
void one2n(int n, int cnt=1){
    if(cnt>n) return;
    cout<<cnt;
    one2n(n, cnt+1);
}
//BACKTRACKING
void oneton(int n){
    if(n<1) return;
    oneton(n-1);
    cout<<n;
}

void n2one(int n, int cnt=1){
    if(cnt>n) return;
    cout<<n-cnt+1<<"\n";
    n2one(n, cnt+1);
}

//O(n)
int sumn(int n, int sum=0){
    if(n<1) return sum;
    sum+=n;
    sumn(n-1, sum);
}

//O(n)
int factorial(int n, int f=1){
    if(n<=1) return f;
    return factorial(n-1, f*n);
}

//O(2^n), O(n)
int Fib(int n){
    if(n<=1) return n;
    return Fib(n-1)+Fib(n-2);
}

int normalize(char x) {
    if (x >= 'A' && x <= 'Z') { // if capital, see its small version
        return x - 'A' + 'a';
    } else if ((x >= 'a' && x <= 'z') || (x >= '0' && x <= '9'))
        return x;
    else {
        return -1;
    }
}
bool isPalindrome1(const string& s, int front, int back) {
    if (front >= back) {
        return true;
    }
    if (normalize(s[front]) == -1 && front < s.size() - 1) {
        return isPalindrome1(s, front + 1, back);
    } else if (normalize(s[back]) == -1 && back > 0) {
        return isPalindrome1(s, front, back - 1);
    } else {
        if (normalize(s[front]) != normalize(s[back])) {
            return false;
        }
        return isPalindrome1(s, front+1, back-1);
    }
}




double myPow1(double x, int n) {
    if (n == 0)
        return 1.0;
    if (n == 1)
        return x;
    if(n>1) return myPow1(x, n - 1) * x;
    else{
        return 1/myPow1(x, -1*n);
    }
}

void revarr(vector<int>& arr, int low, int high){
    if(low>=high) return;
    int temp=arr[low];
    arr[low]=arr[high];
    arr[high]=temp;
    revarr(arr, low+1, high-1);
}

int atoi(const string& s, int front = 0, long long result = 0, int sign=1){
    if(front>s.size() || !(s[front]>='0' && s[front]<='9')){
        return result*sign;
    }
    result = result * 10 + (s[front]-'0');

    if(result*sign >= INT_MAX) return INT_MAX;
    else if(result*sign <= INT_MIN) return INT_MIN;
    return atoi(s, front+1, result, sign);
}
int myAtoi(string s) {
    int i=0;
    int n=s.size();
    while(i<n && s[i]==' '){
        i++;
    }
    int sign=1;
    if(s[i] == '+' || s[i] == '-'){
        if(s[i]=='-') sign=-1;
        i++;
    }

    return atoi(s, i, 0, sign);
}

long long power(long long a, long long n, long long ans){
    static int MOD = 1e9+7;
    if(n==0) return ans%MOD;
    if(n%2==1){
        return power(a*(a%MOD), n/2, ans*(a%MOD));
    }
    else return power(a*(a%MOD), n/2, ans);
}

int countGoodNumbers(int n, int i=0){
    static const int MOD = 1e9+7;
    int result = 0;
    if(i==n) return 1;
    if(i%2==0){
        for(int i: {0,2,4,6,8}){
            result = (result + countGoodNumbers(n, i+1)) % MOD;
        }
    }
    else{
        for(int i: {2,3,5,7}){
            result = (result + countGoodNumbers(n, i+1)) % MOD;
        }
    }
    return result;
}

void insert_top(int ele, stack<int>& s){
    if(s.empty() || s.top()<=ele) {
        s.push(ele);
        return;
    }
    
    int a = s.top();
    s.pop();
    insert_top(ele, s);
    s.push(a);
}
void sortStack(stack<int>& s){
    if(s.empty()) return;

    int topele=s.top();
    s.pop();

    sortStack(s);

    insert_top(topele, s);
}

void insertatbottom(stack<int>& s, int a){
    if(s.empty()){
        s.push(a); return;
    }

    int topelement = s.top();
    s.pop();

    insertatbottom(s, a);
    s.push(topelement);
}
void reverseStack(stack<int>& s){
    if(s.empty()){
        return;
    }

    int topELement = s.top();
    s.pop();

    reverseStack(s);

    insertatbottom(s, topELement);
}

// unordered_set<string> generateParenthesis(int n) {
//     if(n==0) return {};
//     if(n==1) return {"()"};

//     unordered_set<string> prev=generateParenthesis(n-1);
//     unordered_set<string> curr;

//     for(const string& s: prev){
//         curr.insert(s+"()");
//         curr.insert("()"+s);
//         curr.insert("("+ s + ")");
//     }

//     return curr;
// }



vector<string> add2power(vector<string>& p, char a, int n){
    for(int i =0; i<n; ++i){
        string temp=p[i];
        temp.push_back(a);
        p.push_back(temp);
    }
    string ss; ss.push_back(a); //or p.emplace_back(1, a);
    p.push_back(ss);
    return p;
}
vector<string> powerset(string s){
    if (s.size()==0) return {};
    if (s.size()==1) return {s};

    char last_element = s[s.size()-1];
    s.pop_back();

    vector<string> pset = powerset(s);

    return add2power(pset, last_element, pset.size());
}
//Backtracking
void powerset(int i, vector<int>& nums, vector<int>& curr, vector<vector<int>>& res){
    if(i == nums.size()){
        res.push_back(curr);
        return;
    }

    //take the current element or leave it
    //take
    curr.push_back(nums[i]);
    powerset(i+1, nums, curr, res);
    curr.pop_back();

    //leave
    powerset(i+1, nums, curr, res);
}
vector<vector<int>> subsets(vector<int>& nums) {
    vector<vector<int>> res;
    vector<int> curr;
    powerset(0, nums, curr, res);
    return res;
}

vector<string> binarystring(int n){
    if(n == 0) return {};
    if(n==1) return {"1", "0"};

    vector<string> prevstr=binarystring(n-1);

    vector<string> res;
    for(string& s: prevstr){
        //cout<<"s "<< s<<endl;
        // string temp=s;
        // s.push_back('0');
        res.push_back(s + '0');
        if(s.back() != '1'){
            res.push_back(s+'1');
        }
    }

    return res;
}

int cntsubseq(const vector<int>& nums, int k, int i=0, int sum=0){
    if(i>=nums.size()){
        if(k==sum){
            return 1;
        }
        return 0;
    }
    //not changing sum outside or else would have to subtract nums[i] again before calling b
    int a = cntsubseq(nums, k, i+1, sum+nums[i]);
    int b = cntsubseq(nums, k, i+1, sum);

    return a+b;
}

bool ksubseq(const vector<int>& nums, int k, int i=0, int sum=0){
    if(i==nums.size()){
        return(sum==k);
    }

    bool a = ksubseq(nums, k, i+1, sum);
    if(a) return 1;
    bool b = ksubseq(nums, k, i+1, sum+nums[i]);
    if(b) return 1;
    return 0;
}


void csBacktrack(vector<int>& candidates, vector<vector<int>>& res, vector<int>& curr, int target, int i=0, int sum=0){
    //base cases
    if(sum==target){
        res.push_back(curr);
        return;
    }
    if(i==candidates.size() || sum>target) return;

    //include, stay; include, move; exclude, move
    //either include and stay or exclde and move
    //include and stay
    curr.push_back(candidates[i]);
    csBacktrack(candidates, res, curr, target, i, sum+candidates[i]);
    curr.pop_back();
    //exclude and move
    csBacktrack(candidates, res, curr, target, i+1, sum);
}
vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
    vector<vector<int>> res;
    vector<int> curr;

    csBacktrack(candidates, res, curr, target);
    return res;
}

void cs2Backtrack(int i, int sum, vector<int>& candidates, int target, vector<int>& curr, vector<vector<int>>& res){
    if(sum==target){
        res.push_back(curr);
        return;
    }
    if(i==candidates.size() || sum>target) return;

    
    curr.push_back(candidates[i]);
    cs2Backtrack(i+1, sum+candidates[i], candidates, target, curr, res);
    curr.pop_back();
    int next_ind=i+1;
    while(next_ind<candidates.size() && candidates[next_ind] == candidates[i]){
        next_ind++;
    }
    cs2Backtrack(next_ind, sum, candidates, target, curr, res);

}
vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
    vector<vector<int>> res; 
    vector<int> curr;
    vector<vector<int>> result;
    sort(candidates.begin(), candidates.end());
    cs2Backtrack(0, 0, candidates, target, curr, res);
    return res;
}


void sumbacktrack(int i, int sum, vector<int>& nums, vector<int>& result){
    if(i==nums.size()){
        result.push_back(sum);
        return;
    }

    sumbacktrack(i+1, sum, nums, result);
    sumbacktrack(i+1, sum+nums[i], nums, result);
}
vector<int> sumOsubsets(vector<int>& nums){
    vector<int> result;
    sumbacktrack(0, 0, nums, result);
    sort(result.begin(), result.end());
    return result;
}

void swdbacktrack(int i, vector<int>& nums, vector<vector<int>>& res, vector<int>& curr){
    if(i==nums.size()){
        res.push_back(curr);
        return;
    }

    curr.push_back(nums[i]);
    swdbacktrack(i+1, nums, res, curr);
    curr.pop_back();

    int nxt=i+1;
    while(nxt<nums.size() && nums[nxt]==nums[i]) nxt++;
    swdbacktrack(nxt, nums, res, curr);
}
vector<vector<int>> subsetsWithDup(vector<int>& nums) {
    sort(nums.begin(), nums.end());
    vector<vector<int>> result;
    vector<int> curr;
    swdbacktrack(0, nums, result, curr);
    return result;
}

void cs3Backtrack(int i, int sum, int k, int n, vector<vector<int>>& result, vector<int>& curr){
    if(curr.size()==k){
        if(sum==n) result.push_back(curr);
        return;
    }
    if(i>9) return;

    //take current element
    curr.push_back(i);
    cs3Backtrack(i+1, sum+i, k, n, result, curr);
    curr.pop_back();

    //don't take
    cs3Backtrack(i+1, sum, k, n, result, curr);
}
vector<vector<int>> combinationSum3(int k, int n) {
    //all combos of k numbers that sum up to n
    // only numbers 1 through 9 are used, each number at most once
    vector<vector<int>> result;
    vector<int> curr;
    cs3Backtrack(1, 0, k, n, result, curr);
    return result;
}

void lettercombos(int i, string& currstr, string& digits, const vector<string>& mapping, vector<string>& res){
    if(currstr.size() == digits.size()){
        res.push_back(currstr);
        return;
    }

    for(int j=0; j < mapping[(int)digits[i]].size(); ++j){
        currstr.push_back(mapping[(int)digits[i]][j]);
        lettercombos(i+1, currstr, digits, mapping, res);
        currstr.pop_back();
    }
}
vector<string> letterCombinations(string digits) {
    vector<string> mapping = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    //mapping[i] gives mapping of i
    string currstr;
    vector<string> res;
    lettercombos(0, currstr, digits, mapping, res);
    return res;
}

void gp(int open, int closed, int n, vector<string>& res, string& curr){
    if(closed == n){
        if(open==n) res.push_back(curr);
        return;
    }
    if(open>n) return;
    
        //open
    curr.push_back('(');
    gp(open+1, closed, n, res, curr);
    curr.pop_back();

    if(open>closed){
        curr.push_back(')');
        gp(open, closed+1, n, res, curr);
        curr.pop_back();
    }

    
}
vector<string> generateParenthesis(int n){
    vector<string> S;
    string curr="(";
    gp(1, 0, n, S, curr);
    return S;
}


void PPartitionBacktrack(int start, string& s, vector<string>& currv, vector<vector<string>>& res){
    if(start==s.size()){
        res.push_back(currv);
        return;
    }

    for(int i=start; i<s.size(); ++i){
        if(ispalindrome(s, start, i)){
            currv.emplace_back(s, start, i-start+1);
            PPartitionBacktrack(i+1, s, currv, res);
            currv.pop_back();
        }
    }
}
vector<vector<string>> palindromePartition(string& s){
    vector<string> curr;
    vector<vector<string>> res;
    PPartitionBacktrack(0, s, curr, res);
    return res;
}
bool ispalindrome(string& s, int start, int end){   //both inclusive
    while(start<end){
        if(s[start]!= s[end]) return false;
        start++; end--;
    }
    return true;
}


bool ebacktrack(int i, int j, int index, vector<vector<char>>& board, string& word) {
    if(index == word.size()) return true;
    if(i<0 || j<0 || i>=board.size() || j>=board[0].size()) return false;
    if(word[index] != board[i][j]) return false;

    char temp = board[i][j];
    board[i][j] = '#';        //set it back
    bool found = (ebacktrack(i+1, j, index+1, board, word) || ebacktrack(i-1, j, index+1, board, word) || ebacktrack(i, j+1, index+1, board, word) || ebacktrack(i, j-1, index+1, board, word));
    board[i][j] = temp;
    return found;
}
bool exist(vector<vector<char>>& board, string word) {
    for(int i=0; i < board.size(); ++i){
        for(int j=0; j < board[0].size(); ++j){
            if(ebacktrack(i, j, 0, board, word)){
                return true;
            }
        }
    }
    return false;
}

//cell by cell (TLE)
void NQBacktrack(int i, int j, int n, string& row, vector<string>& curr,
                     vector<vector<string>>& res, vector<vector<int>>& queens) {
    if (i == n) {
        if (queens.size() == n) {
            res.push_back(curr);            }
        return;
    }

    bool a = false;
    for (vector<int> v : queens) {
        if (v[0] == i || v[1] == j || v[0] - v[1] == i - j ||
            v[0] + v[1] == i + j) {
            a = true;
            break;
        }
    }

    if (row.size() == n) {
        curr.push_back(row);
        row = "";
    }
    string temp = row;

    // can always try pushing a '.'
    row.push_back('.');
    if (j < n - 1)
        NQBacktrack(i, j + 1, n, row, curr, res, queens);
    else {
        curr.push_back(row);
        string temp = row;
        row = "";
        NQBacktrack(i + 1, 0, n, row, curr, res, queens);
        curr.pop_back();
        row = temp;
    }
    row.pop_back();

    if (!a) {
        // insert queen:
        row.push_back('Q');
        queens.push_back({i, j});
        if (j < n - 1)
            NQBacktrack(i, j + 1, n, row, curr, res, queens);
        else {
            curr.push_back(row);
            string temp = row;
            row = "";
            NQBacktrack(i + 1, 0, n, row, curr, res, queens);
            row = temp;
            curr.pop_back();
        }
        queens.pop_back();
        row.pop_back();
    }
}
vector<vector<string>> NQueens(int n) {
    vector<vector<string>> res;
    vector<string> curr;
    string row;
    vector<vector<int>> queens;
    NQBacktrack(0, 0, n, row, curr, res, queens);
    return res;
}

//Row by row, also changed the lookup from Queens to three vector<bool>'s
void NQueenbacktrack(int i, int n, vector<string>& board,vector<vector<string>>& res, vector<bool>& col,
    vector<bool>& diag, vector<bool>& adiag) {
    if (i == n) {
        res.push_back(board);
        return;
    }

    for (int j = 0; j < n; ++j) {
        if (col[j] || diag[i - j + n - 1] || adiag[i + j])
            continue;
        board[i][j] = 'Q';
        col[j] = true;
        diag[i - j + n - 1] = true;
        adiag[i + j] = true;
        NQueenbacktrack(i + 1, n, board, res, col, diag, adiag);
        board[i][j] = '.';
        col[j] = false;
        diag[i - j + n - 1] = false;
        adiag[i + j] = false;
    }
}
vector<vector<string>> solveNQueens(int n) {
    vector<vector<string>> res;
    vector<vector<int>> queens;
    vector<string> board(n, string(n, '.'));
    vector<bool> col(n, false);
    vector<bool> diag(2 * n - 1, false);
    vector<bool> adiag(2 * n - 1, false);
    NQueenbacktrack(0, n, board, res, col, diag, adiag);
    return res;
}


bool valid(vector<vector<char>>& board){
    for(int box=1; box<=9; ++box){
        unordered_set<char> s;
        int a = 3* ((box-1)/3);
        int b = box%3==0 ? 6: 3*((box%3) - 1); 
        for(int i=a; i<=a+2; ++i){
            for(int j=b; j<=b+2; ++j){
                if(s.count(board[i][j])) return false;
                s.insert(board[i][j]);
            }
        }
    }
    return true;
}
bool sudokubacktrack(int r, int c, vector<vector<char>>& board, vector<vector<bool>>& row, vector<vector<bool>>& col, vector<vector<bool>>& boxes) {
    if (r == 9) {
            return true;
    }

    int next_r = (c == 8) ? r + 1 : r;
    int next_c = (c == 8) ? 0 : c + 1;

    if (board[r][c] != '.')
        return sudokubacktrack(next_r, next_c, board, row, col, boxes);

    int boxind = (r / 3) * 3 + c / 3;
    // unordered_set<char> boxinds;
    for (int ele = 1; ele <= 9; ++ele) {
        if (row[r][ele] || col[c][ele] ||
            boxes[boxind][ele])
            continue;
        // insert ele
        //ele = ele - '0';
        row[r][ele] = true;
        col[c][ele] = true;
        boxes[boxind][ele] = true;
        board[r][c] = ele +'0';
        if(sudokubacktrack(next_r, next_c, board, row, col, boxes)) return true;
        row[r][ele] = false;
        col[c][ele] = false;
        boxes[boxind][ele] = false;
        board[r][c] = '.';
    }

    return false;
}
void solveSudoku(vector<vector<char>>& board) {
    vector<vector<bool>> row(9, vector<bool>(10, false)), col(9, vector<bool>(10, false)), boxes(9, vector<bool>(10,false));
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; ++j) {
            if (board[i][j] != '.') {
                char val = board[i][j] - '0';
                row[i][val] = true;
                col[j][val] = true;
                int boxind = (i / 3) * 3 + j / 3;
                boxes[boxind][val] = true;
            }
        }
    }

    sudokubacktrack(0, 0, board, row, col, boxes);
}

//only works if the string has operator after each digit
int evalExp1(string& s){
    if(s.size() == 0) return 0;
    if(s.size() == 1) return s[0] - '0';
    int res = s[0] - '0';
    char sign = '+';
    int index = 0;// char lastsign=sign;

    while(index < s.size()-1){
        char lastsign = sign;
        cout<<lastsign<<endl;
        int first = lastsign == '*'? res: s[index] - '0';
        sign = s[index+1];
        int second = s[index+2] - '0';
        if(sign == '+' || sign == '-'){
            res = (sign == '+')? (res + second): (res - second);
            index+=2;
        }

        else{
            res = (lastsign == '+')? (res - first): (res + first);
            //cout<<lastsign<<endl;
            int temp = first;
            while(index < s.size()-1 && sign == '*'){
                temp = temp * second;
                index+=2;
                first = second;
                sign = s[index+1];    
                second = s[index+2] - '0';
            }
            res = (lastsign == '+')? (res + temp): (res - temp);
            //cout<<"HEY "<< res<< endl<<lastsign<<endl;
        }
        
    }
    return res;
}
int evalExp(string& s){
    int current = 0;
    int sign = '+';
    int res = 0;
    int last = 0;

    for(int i=0; i<s.size(); ++i){ 
        
        if(isdigit(s[i])){
            current = current*10 + (s[i] - '0');
        }

        if(!isdigit(s[i]) && s[i]!= ' ' || i == s.size()-1){
            if(sign == '+'){
                res+=last;
                last = current;
            }
            else if(sign == '-'){
                res+=last;
                last = -current;
            }
            else if(sign == '*'){
                last = last * current;
            }
            sign = s[i];
            current = 0;
        }

        
    }
}


};

int main(){
    solution sol;
    string s = "Hello";
};