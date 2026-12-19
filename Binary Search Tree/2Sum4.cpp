#include<unordered_set>
#include<stack>
using namespace std;

//Leetcode 653. Two Sum IV - Input is a BST

struct TreeNode{
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int v): val(v), left(nullptr), right(nullptr){}
};

//O(n), O(n)
bool find(TreeNode* root, int k, unordered_set<int>& present){
    if(!root) return false;

    bool left = find(root->left, k, present);
    
    if(left || present.find(k - root->val) != present.end()) return true;
    present.insert(root->val);

    return find(root->right, k, present);
}
bool FindTarget(TreeNode* root, int k){
    unordered_set<int> present;
    return find(root, k, present);
}

//O(n), O(h)    use two pointers

void goLeft(TreeNode* node, stack<TreeNode*>& leftAncestors){
    while(node){
        leftAncestors.push(node);
        node = node->left;
    }
}
void goRight(TreeNode* node, stack<TreeNode*>& rightAncestors){
    while(node){
        rightAncestors.push(node);
        node = node->right;
    }
}

bool findTarget(TreeNode* root, int k){
    stack<TreeNode*> leftAncestors;
    stack<TreeNode*> rightAncestors;    
    goLeft(root, leftAncestors);        //now leftAncestors.top() is the smallest element
    goRight(root, rightAncestors);      //rightAncestors.top() is the largest element

    TreeNode* left = leftAncestors.top();
    TreeNode* right = rightAncestors.top();
    while(!leftAncestors.empty() && !rightAncestors.empty()){
        if(left != right && left->val + right->val == k) return true;
        else if(left->val + right->val > k){
            //move right pointer to the next smaller element
            rightAncestors.pop();
            if(right->left){
                goRight(right->left, rightAncestors);
            }

            if(!rightAncestors.empty()) right = rightAncestors.top();
        }
        else{
            leftAncestors.pop();
            if(left->right){
                goLeft(left->right, leftAncestors);
            }
            if(!leftAncestors.empty()) left = leftAncestors.top();
        }
    }
    return false;
}

// class BSTIterator {
// private:
//     std::stack<TreeNode*> st;
//     bool reverse; // true = Right-to-Left (Largest to Smallest)
//                   // false = Left-to-Right (Smallest to Largest)

//     void pushAll(TreeNode* node) {
//         while (node != nullptr) {
//             st.push(node);
//             if (reverse) {
//                 node = node->right; // Drill right for reverse iterator
//             } else {
//                 node = node->left;  // Drill left for forward iterator
//             }
//         }
//     }

// public:
//     BSTIterator(TreeNode* root, bool isReverse) : reverse(isReverse) {
//         pushAll(root);
//     }

//     int next() {
//         TreeNode* topNode = st.top();
//         st.pop();
        
//         if (reverse) {
//             pushAll(topNode->left);
//         } else {
//             pushAll(topNode->right);
//         }
        
//         return topNode->val;
//     }
// };

// bool findTarget(TreeNode* root, int k) {
//     if (!root) return false;

//     // left: yields smallest to largest
//     BSTIterator left(root, false); 
//     // right: yields largest to smallest
//     BSTIterator right(root, true); 

//     int l = left.next();
//     int r = right.next();

//     // Standard two-pointer logic
//     while (l < r) {
//         if (l + r == k) return true;
        
//         if (l + r < k) {
//             l = left.next();
//         } else {
//             r = right.next();
//         }
//     }
    
//     return false;
// }