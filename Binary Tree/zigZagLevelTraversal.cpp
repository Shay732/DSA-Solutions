#include<algorithm>
#include<queue>
using namespace std;

//Leetcode 103. Binary Tree ZigZag Level Order Traversal

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//Reverse the current level vector for alternate levels
//O(n), O(n)
vector<vector<int>> zigZagLevelOrder(TreeNode* root) {
    if(!root) return {};
    vector<vector<int>> res;
    queue<TreeNode*> q;
    q.push(root);
    bool l2r = 0;

    while(!q.empty()){
        vector<int> currLevel;
        int levelSize = q.size();
        for(int i = 0; i < levelSize; ++i){
            TreeNode* curr = q.front();
            q.pop();
            currLevel.push_back(curr->val);
            if(curr->left) q.push(curr->left);
            if(curr->right) q.push(curr->right);
        }
        if(l2r) reverse(currLevel.begin(), currLevel.end());
        l2r = 1 - l2r;
        res.push_back(currLevel);
    }
    return res;
}

vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
    if(!root) return {};
    vector<vector<int>> res;
    queue<TreeNode*> q;
    q.push(root);
    bool l2r = 0;

    while(!q.empty()){
        int levelSize = q.size();
        vector<int> currLevel(levelSize);
        for(int i = 0; i < levelSize; ++i){
            TreeNode* curr = q.front();
            q.pop();
            int index = l2r? levelSize-1-i: i;
            currLevel[index] = curr->val;
            if(curr->left) q.push(curr->left);
            if(curr->right) q.push(curr->right);
        }
        l2r = 1 - l2r;
        res.push_back(currLevel);
    }
    return res;
}