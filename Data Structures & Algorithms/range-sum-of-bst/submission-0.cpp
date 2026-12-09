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
    int dfs(TreeNode* root, int low, int high, int sum){
        if(!root)
            return 0;
        if(root->val >= low || root->val <= high){
            sum += dfs(root->left, low, high, sum);
            sum += dfs(root->right, low, high, sum);
        }
        else
            return 0;
        return sum;
    }
    int rangeSumBST(TreeNode* root, int low, int high) {
        if(!root) return 0;

        if(root -> val < low)
            return rangeSumBST(root -> right, low, high);
        if(root -> val > high)
            return rangeSumBST(root -> left, low, high);
        
        return root -> val + rangeSumBST(root->left, low, high) + rangeSumBST(root->right, low, high);
    }
};