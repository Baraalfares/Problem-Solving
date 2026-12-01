class Solution {
public:
    int minimizeMax(vector<int>& nums, int p) {
        sort(nums.begin(), nums.end());
        int low = 0;
        int high = nums[nums.size() - 1] - nums[0];

        while(low < high){
            int mid = low + (high - low) / 2;

            int pairs = 0;
            for(int i = 0 ; i + 1 < nums.size();){
                if(nums[i + 1] - nums[i] <= mid){
                    i += 2;
                    pairs++;
                }
                else
                    i++;
            }

            if(pairs >= p){
                high = mid;
            }
            else
                low = mid + 1;
        }
        return low;
    }
};