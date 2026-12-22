class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> alph(26, 0);
        for (char c : s) {
            alph[c - 'a']++;
        }

        int d = 0;
        for (int i = 0; i < 26; i++) {
            if (alph[i] > 0) {
                d++;
            }
        }

        if (d <= k) {
            return 0;
        }

        sort(alph.begin(), alph.end());
        int ans = 0;
        // Non-zero frequencies start at index (26 - d).
        // Delete the (d - k) smallest non-zero frequencies:
        for (int j = 26 - d; j < 26 - k; j++) {
            ans += alph[j];
        }
        return ans;
    }
};
