/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
public:
    bool valid(TreeNode* root, long leftval, long rightval){
        if(!root) return true;
        if(root -> val <= leftval || root -> val >= rightval) return false;

        return valid(root->left, leftval, root -> val) && valid(root -> right, root -> val, rightval);
        
    }
    bool isValidBST(TreeNode* root) {
        if(!root) return false;
        return valid(root, LONG_MIN, LONG_MAX);
    }
};
