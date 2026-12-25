class Solution {
public:
    void dfs(int n, const string& s, vector<string>& res, int open, int close){
        if(close > open || open > n) return;

        if(open == n && close == n){
            res.push_back(s);
            return;
        }

        dfs(n, s + '(', res, open + 1, close);
        dfs(n, s + ')', res, open, close + 1);
    }
    vector<string> generateParenthesis(int n) {
        string s = "";
        vector<string>res;
        dfs(n, s, res, 0, 0);
        return res;
    }
};