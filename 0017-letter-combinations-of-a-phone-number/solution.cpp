class Solution {
   public:
    const string letters[10] = {
        "",      // 0
        "",      // 1
        "abc",   // 2
        "def",   // 3
        "ghi",   // 4
        "jkl",   // 5
        "mno",   // 6
        "pqrs",  // 7
        "tuv",   // 8
        "wxyz"   // 9
    };

    void dfs(string& digits, int i, string& curr, vector<string>& res){
        if(curr.size() == digits.size()){
            res.push_back(curr);
            return;
        }
        for(char c : letters[digits[i] - '0']){
            curr += c;
            dfs(digits, i + 1, curr, res);
            curr.pop_back();
        }
    }
    vector<string> letterCombinations(string digits) {
        if(digits.empty()) return {};

        string curr = "";
        vector<string> res;
        dfs(digits, 0, curr, res);
        return res;
    }
};
