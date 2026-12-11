class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m) return false;

        // prefEnd[i]: earliest index in t where s[0..i-1] finishes matching
        vector<int> prefEnd(n + 1, m);
        prefEnd[0] = -1;
        int j = 0;
        for (int i = 0; i < n && j < m; i++) {
            while (j < m && t[j] != s[i]) j++;
            if (j < m) {
                prefEnd[i + 1] = j;
                j++;
            } else {
                break;
            }
        }

        // If the entire string s already matches as a subsequence of t
        if (prefEnd[n] < m) return true;

        // suffStart[i]: latest index in t where s[i+1..n-1] starts matching from the right
        vector<int> suffStart(n, -1);
        suffStart[n - 1] = m;
        int k = m - 1;
        for (int i = n - 1; i >= 1 && k >= 0; i--) {
            while (k >= 0 && t[k] != s[i]) k--;
            if (k >= 0) {
                suffStart[i - 1] = k;
                k--;
            } else {
                break;
            }
        }

        // Check if replacing s[i] with some character t[mid] (prefEnd[i] < mid < suffStart[i]) works
        for (int i = 0; i < n; i++) {
            if (prefEnd[i] != m && suffStart[i] != -1 && prefEnd[i] + 1 < suffStart[i]) {
                return true;
            }
        }

        return false;
    }
};