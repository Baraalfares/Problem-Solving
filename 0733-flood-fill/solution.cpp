class Solution {
public:
    void dfs(vector<vector<int>>& image, int original, int color, int i, int j){
        if(i < 0 || i >= image.size() || j < 0 || j >= image[0].size() || image[i][j] != original) return;

        image[i][j] = color;

        dfs(image, original, color, i + 1, j);
        dfs(image, original, color, i - 1, j);
        dfs(image, original, color, i, j + 1);
        dfs(image, original, color, i, j - 1);
    }
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        int original = image[sr][sc];
        if(color == original) return image;
        dfs(image, original, color, sr, sc);
        return image;
    }
};