class Solution {
public:
    void dfs(vector<int>& nums, int i, vector<vector<int>>& res){
        if(i == nums.size()){
            res.push_back(nums);
            return;
        }
        unordered_set<int> tried;
        for(int j = i ; j < nums.size() ; j++){
            if(tried.count(nums[j])) continue;
            tried.insert(nums[j]);

            swap(nums[i], nums[j]);
            dfs(nums, i + 1, res);
            swap(nums[i], nums[j]);
        }
    }
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        vector<vector<int>>res;
        dfs(nums, 0, res);
        return res;
    }
};