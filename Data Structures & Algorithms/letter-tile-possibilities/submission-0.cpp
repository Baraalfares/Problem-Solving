class Solution {
public:
    unordered_set<string>st;
    vector<bool>used;
    void backtrack(string& tiles, string& s){
        if(!s.empty()){
            st.insert(s);
        }
        if(s.size() == tiles.size()){
            return;
        }
        for(int i = 0; i < tiles.size() ; i++){
            if(used[i]) continue;

            used[i] = true;

            s += tiles[i];
            backtrack(tiles, s);
            s.pop_back();

            used[i] = false;
        }
    }
    int numTilePossibilities(string tiles) {
        used = vector<bool>(tiles.size(), false);
        string s = "";
        backtrack(tiles, s);
        return st.size();
    }
};