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
    bool contains(TreeNode* root, int val){
        if(!root) return 0;

        while(root){
            if(root -> val == val) return true;

            if(val < root -> val) root = root -> left;
            else root = root -> right;
        }
        return false;
    }

    bool dfs(TreeNode* root1, TreeNode* root2, int target){
        if(!root1 || !root2) return false;

        long long needed = (long long) target - root1->val;

        if(contains(root2, needed)) return true;

        return dfs(root1 -> left, root2, target) || dfs(root1->right, root2, target);
    }
    bool twoSumBSTs(TreeNode* root1, TreeNode* root2, int target) {
        return dfs(root1, root2, target);
    }
};
