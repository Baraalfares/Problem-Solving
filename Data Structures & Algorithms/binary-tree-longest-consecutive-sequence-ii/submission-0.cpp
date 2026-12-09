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
    int maxLength = 0;
    pair<int, int> dfs(TreeNode* node) {
        if (!node) return {0, 0};

        int inc = 1, dec = 1;

        if (node->left) {
            auto [leftinc,leftdec] = dfs(node->left);

            if (node->val - node->left->val == 1) inc = max(inc, leftinc + 1);
            if (node->left->val - node->val == 1) dec = max(dec, leftdec + 1);
        }

        if (node->right) {
            auto [rightinc,rightdec] = dfs(node->right);

            if (node->val - node->right->val == 1) inc = max(inc, rightinc + 1);
            if (node->right->val - node->val == 1) dec = max(dec, rightdec + 1);
        }

        maxLength = max(maxLength, inc + dec - 1);
        return {inc, dec};
    }
    int longestConsecutive(TreeNode* root) {
        if (!root) return 0;
        dfs(root);
        return maxLength;
    }
};
