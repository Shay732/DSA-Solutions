using namespace std;

//Leetcode 114: Flatten Binary Tree to Linked List

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//reverse postorder is preorder(right first)
TreeNode* prev = nullptr;
void flatten(TreeNode* root){
    if(!root) return;

    flatten(root->right);
    flatten(root->left);
    root->right = prev;
    root->left = nullptr;

    prev = root;
}