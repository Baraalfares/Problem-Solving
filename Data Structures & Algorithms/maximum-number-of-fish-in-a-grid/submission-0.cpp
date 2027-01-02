class Solution {
public:
    int graph(vector<vector<int>>& grid, int i, int j){
        if(i < 0 || i >= grid.size() || j < 0 || j >= grid[0].size() || grid[i][j] == 0)
            return 0;
        int original = grid[i][j];
        grid[i][j] = 0;

        return original + graph(grid, i + 1, j) + graph(grid, i - 1, j) + graph(grid, i, j + 1) + graph(grid, i, j - 1); 
    }
    int findMaxFish(vector<vector<int>>& grid) {
        int maxi = 0;
        for(int i = 0 ; i < grid.size() ; i++){
            for(int j = 0 ; j < grid[i].size() ; j++){
                if(grid[i][j] != 0){
                    maxi = max(maxi, graph(grid, i, j));
                }
            }
        }
        return maxi;
    }
};