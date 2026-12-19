#include<iostream>
#include<stack>
using namespace std;

//Leetcode 230. Kth Smallest Element in a BST

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};


int KthSmallest(TreeNode* root, int k) {
    int count = 0;
    TreeNode* curr = root;
    stack<TreeNode*> st;
    while (curr || !st.empty()) {
        while (curr) {
            st.push(curr);
            curr = curr->left;
        }

        curr = st.top();
        st.pop();
        count++;

        if(count == k) return curr->val;

        curr = curr->right;
    }
    return curr->val;
}

void inorder(TreeNode* root, int k, int& count, int& result){
    if(count>=k || !root){
        return;
    }

    inorder(root->left, k, count, result);

    count++;
    if(count==k){
        result = root->val;
        return;
    }

    inorder(root->right, k, count, result);
}
int kthSmallest(TreeNode* root, int k){
    int count = 0;
    int result = -1;
    inorder(root, k, count, result);
    return result;
}

int main(){
    TreeNode* a = new TreeNode(3);
    TreeNode* b = new TreeNode(1);
    TreeNode* c = new TreeNode(4);
    TreeNode* d = new TreeNode(2);
    a->left = b;
    a->right = c;
    b->right = d;
    cout<<kthSmallest(a, 4);
}