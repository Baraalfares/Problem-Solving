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
    int count = 0;
    bool dfs(TreeNode* root, int val){
        if(!root) return true;

        bool left = !root -> left || dfs(root -> left, root -> left -> val);
        bool right = !root -> right || dfs(root -> right, root -> right -> val);

        if(!left || !right) return false;

        if((root -> left && root -> left -> val != val) || (root -> right && root -> right -> val != val)){
            return false;
        }

        count++;
        return true;
    }
    int countUnivalSubtrees(TreeNode* root) {
        if(!root) return 0;
        dfs(root, root->val);
        return count;
    }
};
