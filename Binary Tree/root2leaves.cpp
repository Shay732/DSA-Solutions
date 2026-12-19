#include<vector>
#include<string>
using namespace std;

//Leetcode 257. Binary Tree Paths

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//Bottom up O(n^2), O(n^2) worst case
//best/avg: O(n (logn)^2), O(n logn)
vector<string> BinaryTreePaths(TreeNode* root) {
    if(!root) return {};
    if(!root->left && !root->right) return {to_string(root->val)};

    vector<string> left = BinaryTreePaths(root->left);  //vector with all paths from left to leaves
    vector<string> right = BinaryTreePaths(root->right);

    vector<string> res;
    for(string path: left){
        res.push_back(to_string(root->val) + "->" + path);
    }
    for(string path: right){
        res.push_back(to_string(root->val) + "->" + path);
    }

    return res;
}

//Top down
//Time: O(n logn) avg/best, best case; O(n^2) worst case(skewed), much better than bottom up approach
//Space: O((log n)^2), O(n^2) worst case for skewed
void bTP(TreeNode* root, string path, vector<string>& res){
    path += to_string(root->val);

    if(!root->right && !root->left){
        res.push_back(path);
        return;
    }

    path += "->";
    if(root->left) bTP(root->left, path, res);
    if(root->right) bTP(root->right, path, res);
}
vector<string> binaryTreePaths(TreeNode* root){
    vector<string> res;
    bTP(root, "", res);
    return res;
}

//Backtracking one pass by reference path string
//O(n log n) worst/avg case, O(n) best case(skewed)
//SPACE: O(log n) avg/best, O(n) worst(skewed)
void btpBackTrack(TreeNode* root, string& path, vector<string>& res){
    int pathLen = path.size();

    path += to_string(root->val);
    if(!root->right && !root->left){
        res.push_back(path);
        return;
    }
    else{
        path += "->";
        if(root->left) btpBackTrack(root->left, path, res);
        if(root->right) btpBackTrack(root->right, path, res);
    }

    path.erase(pathLen);
}