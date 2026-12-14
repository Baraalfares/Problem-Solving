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
    pair<long long, int> dfs(TreeNode* root, double& avg){
        if(!root) return {0, 0};

        auto[leftSum, leftCount] = dfs(root-> left, avg);
        auto[rightSum, rightCount] = dfs(root -> right, avg);

        long long sum = leftSum + rightSum + root->val;
        int count = leftCount + rightCount + 1;

        avg = max<double>(avg, (double)sum / count);
        return {sum , count};
    }
    double maximumAverageSubtree(TreeNode* root) {
        if(!root) return 0.0;
        double avg = 0.0;
        dfs(root, avg);
        return avg;
    }
};
