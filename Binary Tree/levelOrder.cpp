#include <iostream>
#include <queue>
#include <vector>
using namespace std;

//Leetcode 102. Binary Tree Level Order Traversal

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//O(2*n), O(n)
vector<vector<int>> LevelOrder(TreeNode* root) {
    vector<pair<int, int>> res;         //value, level
    if (!root)
        return {};
    res.push_back({root->val, 0});
    queue<pair<TreeNode*, int>> q;      //node, level it sits on, root is 0 level
    q.push({root, 0});
    while (!q.empty()) {
        if (q.front().first->left) {
            res.push_back(
                {q.front().first->left->val, q.front().second + 1});
            q.push({q.front().first->left, q.front().second + 1});
        }
        if (q.front().first->right) {
            res.push_back(
                {q.front().first->right->val, q.front().second + 1});
            q.push({q.front().first->right, q.front().second + 1});
        }
        q.pop();
    }

    vector<vector<int>> result;
    int i = 0;
    int n = res.size();
    int currentlevel = 0;
    while (i < n) {
        vector<int> curr;       //one vector for each level
        while (i < n && currentlevel == res[i].second) {
            curr.push_back(res[i].first);
            i++;
        }
        result.push_back(curr);
        currentlevel++;
    }

    return result;
}

//O(n), O(n)
vector<vector<int>> levelOrder(TreeNode* root){
    if(!root) return {};
    queue<TreeNode*> q;
    q.push(root);
    vector<vector<int>> res;

    while(!q.empty()){
        vector<int> currentLevel;
        int levelSize = q.size();
        currentLevel.reserve(levelSize);
        for(int i = 0; i < levelSize; ++i){
            TreeNode* node = q.front();
            q.pop();
            currentLevel.push_back(node->val);
            if(node->left) q.push(node->left);
            if(node->right) q.push(node->right);
        }

        res.push_back(move(currentLevel));
    }

    return res;
}