#include<vector>
using namespace std;
//Leetcode 450. Delete Node in a BST

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//O(h), O(h)
TreeNode* deleteNode(TreeNode* root, int key) {
    if(!root) return nullptr;

    if(key < root->val){
        root->left = deleteNode(root->left, key);
    }
    else if(key > root->val){
        root->right = deleteNode(root->right, key);
    }
    else{
        if(!root->left){              //just delete root and place right in its place
            TreeNode* temp = root->right;
            delete root;
            return temp;
        }
        else if(!root->right){
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }
        else{       //place right successor at root's place and delete that successor from the right subtree
            TreeNode* temp = root->right;
            while(temp->left){
                temp = temp->left;
            }

            root->val = temp->val;

            root->right = deleteNode(root->right, temp->val);
        }
    }
    return root;
}