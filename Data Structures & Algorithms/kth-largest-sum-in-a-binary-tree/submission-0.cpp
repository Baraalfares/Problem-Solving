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
    long long kthLargestLevelSum(TreeNode* root, int k) {
        queue<TreeNode*>q;
        q.push(root);
        vector<long long>vec;
        int levels = 0;
        while(!q.empty()){
            int size = q.size();
            long long sum = 0;
            for(int i = 0 ; i < size; i++){
                TreeNode* node = q.front();
                q.pop();
                sum += node -> val;                
                if(node -> left)
                    q.push(node -> left);
                if(node -> right)
                    q.push(node -> right);
            }
            levels++;
            vec.push_back(sum);
        }
        int n = vec.size();
        sort(vec.begin(), vec.end());

        return k <= levels ? vec[n - k] : -1;
    }
};