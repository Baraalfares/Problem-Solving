class Solution {
   public:
    void dfs(int n, int k, int i, vector<int>& curr, vector<vector<int>>& res) {
        if (curr.size() == k) {
            res.push_back(curr);
            return;
        }
        if(i > n) return;

        for (; i <= n; i++) {
            curr.push_back(i);
            dfs(n, k, i + 1, curr, res);
            curr.pop_back();
        }
    }
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>>res;
        vector<int>curr;
        dfs(n , k , 1, curr, res);
        return res;
    }
};