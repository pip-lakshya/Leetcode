class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = s1.size(), m = s2.size();
        // Offset diff by 1000 since consecutive digits have length <= 3 (max 999)
        const int OFFSET = 1000;
        vector<vector<vector<int>>> memo(n + 1, vector<vector<int>>(m + 1, vector<int>(2001, -1)));

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n && j == m) return diff == 0;

            int& res = memo[i][j][diff + OFFSET];
            if (res != -1) return res;

            // 1. Expand a number in s1 (adds to diff)
            if (i < n && isdigit(s1[i])) {
                int num = 0;
                for (int k = i; k < n && isdigit(s1[k]); k++) {
                    num = num * 10 + (s1[k] - '0');
                    if (self(self, k + 1, j, diff + num)) return res = 1;
                }
            }

            // 2. Expand a number in s2 (subtracts from diff)
            if (j < m && isdigit(s2[j])) {
                int num = 0;
                for (int k = j; k < m && isdigit(s2[k]); k++) {
                    num = num * 10 + (s2[k] - '0');
                    if (self(self, i, k + 1, diff - num)) return res = 1;
                }
            }

            // 3. Match characters based on current surplus (diff)
            if (diff > 0) {
                // s1 is ahead by `diff` wildcard chars -> consume a letter from s2
                if (j < m && isalpha(s2[j])) {
                    if (self(self, i, j + 1, diff - 1)) return res = 1;
                }
            } else if (diff < 0) {
                // s2 is ahead by `-diff` wildcard chars -> consume a letter from s1
                if (i < n && isalpha(s1[i])) {
                    if (self(self, i + 1, j, diff + 1)) return res = 1;
                }
            } else {
                // Both are aligned -> current letters must match
                if (i < n && j < m && s1[i] == s2[j]) {
                    if (self(self, i + 1, j + 1, 0)) return res = 1;
                }
            }

            return res = 0;
        };

        return dfs(dfs, 0, 0, 0);
    }
};