#include<vector>
#include<queue>
#include<iostream>
using namespace std;

//Leetcode 701. Insert into a Binary Search Tree

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};


TreeNode* insertIntoBST(TreeNode* root, int val) {
    TreeNode* curr = root;
    while(curr){
        if(curr->val > val){
            if(curr->left) curr = curr->left;
            else {
                curr->left = new TreeNode(val);
                return root;
            }
        }

        else{
            if(curr->right) curr = curr->right;
            else {
                curr->right = new TreeNode(val);
                return root;
            }
        }
    }
    return new TreeNode(val);
}

//if smaller than val, go right(if no right, insert there)
//if larger than val, go left(if no left, insert there)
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

int main(){
    TreeNode* a = new TreeNode(4);
    TreeNode* b = new TreeNode(2);
    TreeNode* c = new TreeNode(7);
    TreeNode* d = new TreeNode(1);
    TreeNode* e = new TreeNode(3);
    a->left = b;
    a->right = c;
    b->left = d;
    b->right = e;
    TreeNode* res = insertIntoBST(a, 5);
    vector<vector<int>> aa = levelOrder(res);
    for(vector<int> v: aa){
        for(int i: v){
            cout<<i<<" ";
        }
        cout<<endl;
    }
    return 0;
}
