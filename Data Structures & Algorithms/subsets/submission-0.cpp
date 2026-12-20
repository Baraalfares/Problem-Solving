class Solution {
public:
    void dfs(vector<int>& nums, int i, vector<int>& current,
             vector<vector<int>>& res) {
        if (i == nums.size()) {
            res.push_back(current);
            return;
        }

        res.push_back(current);

        for (; i < nums.size(); i++) {
            current.push_back(nums[i]);
            dfs(nums, i + 1, current, res);
            current.pop_back();
        }
    }

    vector<vector<int>> subsets(vector<int>& nums) {
        vector<int> current;
        vector<vector<int>> res;
        dfs(nums, 0, current, res);
        return res;
    }
};
