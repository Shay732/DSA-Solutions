#include<queue>
using namespace std;

//Leetcode 222. Count Complete Tree Nodes

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};


//If left->left exists, keep moving and keep track of the rows
//else, the current is the second last level, 
int countNodes(TreeNode* root) {
    
}


//O(n) worst case, just use BFS
int CountNodes(TreeNode* root) {
    if(!root) return 0;
    queue<TreeNode*> q;
    q.push(root);
    int count = 0;
    while (!q.empty()) {
        int levelsize = q.size();
        for (int i = 0; i < levelsize; ++i) {
            TreeNode* node = q.front();
            q.pop();
            if (node->left)
                q.push(node->left);
            if (node->right)
                q.push(node->right);
        }
        count += levelsize;
    }
    return count;
}

int main(){
    return 0;
}