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
    int minswap(vector<int>& values){
        vector<int>sorted = values;
        sort(sorted.begin(), sorted.end());
        unordered_map<int,int>pos;

        for(int i = 0 ; i < values.size() ; i++){
            pos[values[i]] = i;
        }
        int swaps = 0;
        for(int i = 0 ; i < values.size() ; i++){
            if(values[i] == sorted[i]) continue;
            int j = pos[sorted[i]];
            swap(values[i], values[j]);
            pos[values[i]] = i;
            pos[values[j]] = j;
            swaps++;
        }
        return swaps;
    }
    int minimumOperations(TreeNode* root) {
        queue<TreeNode*> q;
        q.push(root);
        int count = 0;
        while (!q.empty()) {
            int size = q.size();
            vector<int>res;
            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();
                res.push_back(node -> val);
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
            count += minswap(res);
        }
        return count;
    }
};
