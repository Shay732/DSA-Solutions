#include<algorithm>
using namespace std;

//Leetcode 235. Lowest Common Ancestor of a Binary Search Tree

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//LCA will be greater than min(p->val, q->val) and smaller than max(p->val, q->val)
//O(h), O(1)
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q){
    TreeNode* currNode = root;
    int mx = max(p->val, q->val);
    int mn = min(p->val, q->val);
    while(currNode && (currNode->val < mn || currNode->val > mx)){
        if(currNode->val > mx){
            currNode = currNode->left;
        }
        else if(currNode->val < mn){
            currNode = currNode->right;
        }
    }   
    return currNode;
}