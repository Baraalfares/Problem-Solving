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
    void dfs(TreeNode* node, TreeNode* parent, int currLength) {
        if(!node)
            return;
        if(parent && node -> val - parent -> val == 1)
            currLength++;
        else
            currLength = 1;
        maxLength = max(maxLength, currLength);

        dfs(node -> left, node, currLength);
        dfs(node -> right, node, currLength);
    }
    int longestConsecutive(TreeNode* root) {
        dfs(root, nullptr, 0);
        return maxLength;
    }
};
