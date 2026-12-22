class Solution {
   public:
    void dfs(vector<int>& nums, int i, vector<int>& current, vector<vector<int>>& res, int target) {
        if (target == 0) {
            res.push_back(current);
            return;
        }
        if(target < 0 || i == nums.size()) return;
        for (; i < nums.size(); i++) {
            current.push_back(nums[i]);
            dfs(nums, i, current, res, target - nums[i]);
            current.pop_back();
        }
    }
    vector<vector<int>> combinationSum(vector<int>& nums, int target) {
        vector<int>current;
        vector<vector<int>>res;
        dfs(nums, 0, current, res, target);
        return res;
    }
};
