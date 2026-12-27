class Solution {
public:
    bool isPalindrome(const string& s, int left, int right) {
    while (left < right) {
        if (s[left] != s[right])
            return false;

        left++;
        right--;
    }

    return true;
}
    void dfs(string& s, int i, vector<vector<string>>& res, vector<string>& curr){
        if(i == s.size()){
            res.push_back(curr);
            return;
        }
        for(int j = i; j < s.size() ; j++){
            if(!isPalindrome(s, i, j)) continue;

            curr.push_back(s.substr(i, j - i + 1));
            dfs(s, j + 1, res, curr);
            curr.pop_back();
        }
    }
    vector<vector<string>> partition(string s) {
        vector<vector<string>> res;
        vector<string> curr;
        dfs(s, 0, res, curr);

        return res;
    }
};