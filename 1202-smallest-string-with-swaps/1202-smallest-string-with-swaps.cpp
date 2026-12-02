class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0); // Initialize parent[i] = i

        // Find with path compression
        auto find = [&](auto& self, int x) -> int {
            if (parent[x] != x) {
                parent[x] = self(self, parent[x]);
            }
            return parent[x];
        };

        // Union sets
        for (const auto& p : pairs) {
            int rootA = find(find, p[0]);
            int rootB = find(find, p[1]);
            if (rootA != rootB) {
                parent[rootA] = rootB;
            }
        }

        // Group indices by their connected component root
        unordered_map<int, vector<int>> components;
        for (int i = 0; i < n; ++i) {
            components[find(find, i)].push_back(i);
        }

        // Sort characters within each component and place them back
        for (auto& [root, indices] : components) {
            string chars = "";
            for (int idx : indices) {
                chars += s[idx];
            }
            
            sort(chars.begin(), chars.end());
            
            for (int i = 0; i < indices.size(); ++i) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};