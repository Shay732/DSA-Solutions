#include<iostream>
#include<queue>
using namespace std;

//Leetcode 100: Same Tree

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//O(n), O(1)

bool isSameTree(TreeNode* p, TreeNode*q){
    if(!p && !q) return true;
    //if failed => at most one of them is null
    else if(!p || !q || p->val!=q->val) return false;
    return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
}

//Traverse using any method and check at each step
bool issametree(TreeNode* p, TreeNode* q){
    queue<pair<TreeNode*, TreeNode*>> qu;
    qu.push({p, q});
    while(!qu.empty()){
        TreeNode* node1 = qu.front().first;
        TreeNode* node2 = qu.front().second;
        qu.pop();

        if(!node1 && !node2) continue;
        else if(!node1 || !node2 || node1->val != node2->val) return false;
        else{
            qu.push({node1->left, node2->left});
            qu.push({node1->right, node2->right});
        }
    }
    return true;
}
