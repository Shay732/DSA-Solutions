#include<climits>
#include<algorithm>
#include<vector>
using namespace std;

//Leetcode 99. Recover Binary Search Tree

struct TreeNode{
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int v): val(v), left(nullptr), right(nullptr){}
};

//inorder traversal should give increasing order
//if order breaks, mark the two as wrong(first, second)
//keep going and if the order breaks again, mark the second of the adjacent pair as the second wrong


void inorder(TreeNode* node, TreeNode* &prev, vector<TreeNode*>& res){
    if(!node) return;

    inorder(node->left, prev, res);

    if(prev && node->val < prev->val){
        if(!res[0]) res[0] = prev;
        res[1] = node;
    }

    prev = node;
    inorder(node->right, prev, res);
}

void recoverTree(TreeNode* root){
    TreeNode* prev = nullptr;
    vector<TreeNode*> res(2);
    res = {nullptr, nullptr};
    inorder(root, prev, res);

    int temp = res[0]->val;
    res[0]->val = res[1]->val;
    res[1]->val = temp;
}