#include <iostream>
using namespace std;

// Leetcode 110. Balanced Binary Tree

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

class SolutionNaive
{
public:
    int maxDepth(TreeNode *root)
    {
        if (!root)
            return 0;
        return 1 + max(maxDepth(root->left), maxDepth(root->right));
        // 1 for the current root
    }

    // O(n^2), O(h) space
    bool isBalanced(TreeNode *root)
    {
        if (!root)
            return true;
        return abs(maxDepth(root->left) - maxDepth(root->right)) <= 1 &&
               isBalanced(root->left) &&
               isBalanced(root->right);
    }
};

class SolutionRepeatedHeight
{
public:
    int maxDepth(TreeNode *root)
    {
        if (!root)
            return 0;
        return 1 + max(maxDepth(root->left), maxDepth(root->right));
    }

    // O(nlogn), O(h)        interesting proof of the time complexity
    bool isBalanced(TreeNode *root)
    {
        if (!root)
            return true;
        return isBalanced(root->left) && isBalanced(root->right) && abs(maxDepth(root->left) - maxDepth(root->right)) <= 1;
    }
};

class SolutionOptimized
{
public:
    // O(n), O(h) don't calculate height fresh for every new node
    int checkHeight(TreeNode *root)
    {
        if (!root)
            return 0;

        int leftHeight = checkHeight(root->left);
        if (leftHeight == -1)
            return -1;

        int rightHeight = checkHeight(root->right);
        if (rightHeight == -1)
            return -1;

        if (abs(leftHeight - rightHeight) > 1)
        {
            return -1;
        }

        return 1 + max(leftHeight, rightHeight);
    }

    bool isBalanced(TreeNode *root)
    {
        return checkHeight(root) != -1;
    }
};

int main(){
    return 0;
}