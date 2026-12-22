class Solution {
public:
    void dfs(vector<int>& nums, int i, vector<int>& current, vector<vector<int>>& res, int target){
        if(target == 0) {
            res.push_back(current);
            return;
        }

        if(target < 0 || i == nums.size()) return;

        for(int j = i; j < nums.size() ; j++){
            if(nums[j] > target) break;
            if(j > i && nums[j] == nums[j - 1]) continue;
            current.push_back(nums[j]);
            dfs(nums, j + 1, current, res, target - nums[j]);
            current.pop_back();
        }
        
    }
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());

        vector<int> current;
        vector<vector<int>> res;
        dfs(candidates, 0, current, res, target);
        return res;
    }
};