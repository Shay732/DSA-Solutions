#include <iostream>
#include <vector>
#include<stack>
using namespace std;

// Leetcode 94. Binary Tree Inorder Traversal

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//Recursion, left, current, right
//O(n), O(h) where h is max depth(n in worst case, log n best case), n is the number of nodes in the tree
void inorder(TreeNode* root, vector<int>& res){
    if(root == nullptr){
        return;
    }
    inorder(root->left, res);
    res.push_back(root->val);
    inorder(root->right, res);
}
vector<int> inorderTraversal(TreeNode *root)
{
    vector<int> res;
    inorder(root, res);
    return res;
}

//Iterative
vector<int> InorderTraversal(TreeNode *root){
    stack<TreeNode*> st;
    vector<int> res;
    TreeNode* curr = root;
    while(curr || !st.empty()){
        while(curr){
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top(); 
        res.push_back(curr->val);
        st.pop();
        curr = curr->right;
    }
    return res;
}