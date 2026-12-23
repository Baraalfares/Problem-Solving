class Solution {
   public:
    void dfs(vector<int>& nums, int i, vector<int>& curr, vector <vector<int>> & res) {
        if (i == nums.size()) {
            res.push_back(curr);
            return;
        }
        res.push_back(curr);
        for (int j = i; j < nums.size(); j++) {
            if(j > i && nums[j] == nums[j - 1]) continue;
            curr.push_back(nums[j]);
            dfs(nums, j + 1, curr, res);
            curr.pop_back();
        }
    }
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<int> curr;
        vector<vector<int>> res;
        dfs(nums, 0, curr, res);
        return res;
    }
};
