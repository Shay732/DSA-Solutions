using namespace std;

//Check if every node's value is equal to the sum of it's children's values
//leaf nodes are considered to satisfy
struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//O(n), O(h)

//Bottom up(Postorder)
bool checkChildrenSum(TreeNode* root) {
    if(!root || (!root->left && !root->right)) return true; //leaf or null
    bool left = checkChildrenSum(root->left);
    if(!left) return false;
    bool right = checkChildrenSum(root->right);
    if(!right) return false;
    int l = root->left != nullptr? root->left->val: 0;
    int r = root->right? root->right->val: 0;
    return (root->val == l+r);
}

//Top down (preorder) better best case complexity than bottom up
//O(1) best case
bool CheckChildrenSum(TreeNode* root){
    if(!root || (!root->right && !root->left)) return true;

    int l = root->left? root->left->val: 0;
    int r = root->right? root->right->val: 0;

    return(root->val == l+r && checkChildrenSum(root->left) && checkChildrenSum(root->right));
}

//In this problem, top down is good because we don't need to do a O(n) operation
//for each node, just check its children's values
//Post order is better when we need to do O(n) or worse operations for every node
//In those problems, we just carry information from the bottom up

int main(){
    return 0;
}