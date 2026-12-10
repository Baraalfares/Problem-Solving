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
    int widthOfBinaryTree(TreeNode* root) {
        if(!root) return 0;
        queue<pair<TreeNode*, long long>>q;
        q.push({root, 0});

        int ans = 0;
        while(!q.empty()){
            int size = q.size();
            int first = q.front().second;
            int last = q.back().second;
            ans = max(ans, (int) last - (int)first + 1);
            for(int i = 0 ; i < size ; i++){
                auto [node, index] = q.front();
                q.pop();
                index -= first;
                if(node -> left){
                    q.push({node -> left, index * 2});
                }
                if(node -> right){
                    q.push({node -> right, index * 2 + 1});
                }
            }
        }
        return ans;
    }
};
