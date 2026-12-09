class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool allowed[128][128] = {false};
        
        for (const auto& m : mappings) {
            allowed[m[0]][m[1]] = true;
        }
        
        int n = s.size();
        int m = sub.size();
        
        for (int i = 0; i <= n - m; ++i) {
            bool ok = true;
            for (int j = 0; j < m; ++j) {
                char a = sub[j];
                char b = s[i + j];
                if (a != b && !allowed[a][b]) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                return true;
            }
        }
        
        return false;
    }
};
