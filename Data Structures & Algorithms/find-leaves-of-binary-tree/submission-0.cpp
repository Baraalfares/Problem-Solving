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
    TreeNode* dfs(TreeNode* root, vector<int>& leaf){
        if(!root) return nullptr;

        if(!root -> left && !root -> right){
            leaf.push_back(root->val);
            return nullptr;
        }
        root -> left = dfs(root->left, leaf);
        root -> right = dfs(root->right, leaf);

        return root;
    }
    vector<vector<int>> findLeaves(TreeNode* root) {
        if(!root) return {};
        vector<int>leaf;
        root = dfs(root,leaf);

        vector<vector<int>>res; 
        res.push_back(leaf);

        auto remaining = findLeaves(root);
        for(auto remain : remaining){
            res.push_back(remain);
        }
        return res;
    }
};
