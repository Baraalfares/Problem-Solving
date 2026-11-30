class Solution {
public:
    bool backspaceCompare(string s, string t) {
        int skip = 0;
        int skipt = 0;
        int i = s.size() - 1;
        int j = t.size() - 1;
        while(j >= 0 || i >= 0){
            while(i >= 0){
                if(s[i] == '#'){
                    skip++;
                    i--;
                }
                else if(skip > 0){
                    skip--;
                    i--;
                }
                else{
                    break;
                }
            }
            while(j >= 0){
                if(t[j] == '#'){
                    skipt++;
                    j--;
                }
                else if(skipt > 0){
                    skipt--;
                    j--;
                }
                else
                    break;
            }

            if(i >= 0 && j >= 0){
                if(s[i] != t[j])
                    return false;
            }
            else if(i >= 0 || j >= 0)
                return false;
            i--;
            j--;
        }
        return true;
    }
};