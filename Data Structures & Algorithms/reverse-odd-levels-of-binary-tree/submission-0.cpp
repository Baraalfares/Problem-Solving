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
    TreeNode* reverseOddLevels(TreeNode* root) {
        queue<TreeNode*>q;
        q.push(root);

        int levels = 0;
        while(!q.empty()){
            vector<TreeNode*>nodes;
            int size = q.size();
            for(int i = 0 ; i < size ; i++){
                TreeNode* node = q.front();
                q.pop();
                if(levels % 2 != 0){
                    nodes.push_back(node);
                }
                if(node -> left) q.push(node -> left);
                if(node -> right) q.push(node -> right);
            }

            for(int i = 0 ; i < nodes.size()/2 ; i++){
                swap(nodes[i] -> val, nodes[nodes.size() - 1 - i]->val);
            }
            levels++;
        }
        return root;
    }
};
