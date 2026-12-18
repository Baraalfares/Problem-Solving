/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Codec {
   public:
    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string s = "";
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            int size = q.size();
            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();
                if (!s.empty()) s += ',';
                if (!node) {
                    s += '#';
                    continue;
                }

                s += to_string(node->val);
                q.push(node->left);
                q.push(node->right);
            }
        }
        return s;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        int i = 0;
        string val = value(data, i);
        if (val.empty() || val == "#") return nullptr;

        TreeNode* root = new TreeNode(stoi(val));
        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            TreeNode* node = q.front();
            q.pop();

            string left = value(data, i);
            if (!left.empty() && left != "#") {
                node->left = new TreeNode(stoi(left));
                q.push(node->left);
            }

            string right = value(data, i);
            if (!right.empty() && right != "#") {
                node->right = new TreeNode(stoi(right));
                q.push(node->right);
            }
        }
        return root;
    }
    string value(string& data, int& i) {
        string val;
        while (i < data.size() && data[i] != ',') {
            val += data[i];
            i++;
        }
        if (i < data.size()) i++;
        return val;
    }
};

// Your Codec object will be instantiated and called as such:
// Codec ser, deser;
// TreeNode* ans = deser.deserialize(ser.serialize(root));