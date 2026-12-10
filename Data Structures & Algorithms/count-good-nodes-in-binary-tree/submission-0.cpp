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
    int dfs(TreeNode* root, int val){
        if(!root) return 0;

        int count = 0;
        if(root -> val >= val){
            val = root -> val;
            count = 1;
        }

        count += dfs(root -> left, val);
        count += dfs(root -> right, val);

        return count;
    }
    int goodNodes(TreeNode* root) {
        if(!root) return 0;
        return dfs(root, root -> val);
    }
};
