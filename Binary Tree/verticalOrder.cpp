#include<queue>
#include<algorithm>
#include<map>
#include<set>
using namespace std;

//Leetcode 987. Vertical Order Traversal of a Binary Tree

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//make a vector that stores the col, row, value of each node, then sort 
//O(n+nlogn) = O(n log n), O(n+n+logn) = O(n)
//O(n log n), O(n)
vector<vector<int>> verticalTraversal(TreeNode* root) {
    queue<pair<TreeNode*, int>> q;
    q.push({root, 0});
    vector<pair<pair<int, int>, int>> v;      //{{col, row}, node->val}
    int maxlevel = 0;
    int minlevel = 0;
    int row = 0;
    while (!q.empty()) {
        int levelsize = q.size();

        for(int i = 0; i < levelsize; ++i){
            TreeNode* curr = q.front().first;
            int currLevel = q.front().second;
            q.pop();

            maxlevel = max(currLevel, maxlevel);
            minlevel = min(minlevel, currLevel);

            if (curr->right) q.push({curr->right, currLevel + 1});
            if (curr->left) q.push({curr->left, currLevel - 1});

            v.push_back({{currLevel, row}, curr->val});
        }
        row++;  //row == 0 for root
    }

    sort(v.begin(), v.end());      //sorts by checking the first value ie col, if col same, checks row, else checks the last element of each member in v, ie value of nodes
    
    vector<vector<int>> res(maxlevel - minlevel + 1);
    for(pair<pair<int, int>, int> p: v){
        res[p.first.first - minlevel].push_back(p.second);
    }

    return res;
}

//Use map, multiset; map sorts the entries based on key automatically as they are added
//Multiset sorts its elements in asc order and allows duplicates
//O(n log n), O(n)
vector<vector<int>> VerticalTraversal(TreeNode* root){
    map<int, map<int, multiset<int>>> nodes;    //nodes[col][row] has a multiset of all values stored at row, col
    queue<pair<TreeNode*, int>> q;      //Node, column
    q.push({root, 0});      //root is at column 0
    int row = 0;
    while(!q.empty()){
        int levelsize = q.size();
        for(int i = 0; i < levelsize; ++i){
            TreeNode* curr = q.front().first;
            int currCol = q.front().second;
            q.pop();

            if(curr->left) q.push({curr->left, currCol-1});
            if(curr->right) q.push({curr->right, currCol+1});

            nodes[currCol][row].insert(curr->val);
        }
        row++;
    }

    vector<vector<int>> res;
    for(auto& col : nodes){         //all columns
        vector<int> currCol;
        for(auto& row: col.second){     //all rows in a col
            for(int val : row.second){      //all values in a row
                currCol.push_back(val);
            }
        }
        res.push_back(currCol);
    }

    return res;
}