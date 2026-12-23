class Solution {
public:
    long long dfs(const string& s, int i, long long end, vector<int>& last){
        if(i == s.size()) return 0;

        int letter = s[i] - 'a';
        end += i - last[letter];
        last[letter] = i;

        return end + dfs(s, i + 1 , end , last);
    }
    long long appealSum(string s) {
        vector<int>last(26, -1);
        return dfs(s, 0, 0, last);
    }
};