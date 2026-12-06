#include <algorithm>
#include <stack>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> out_deg, in_deg;

        for (const auto& pair : pairs) {
            int u = pair[0], v = pair[1];
            adj[u].push_back(v);
            out_deg[u]++;
            in_deg[v]++;
        }

        // Find the starting node of the Eulerian path
        int start = pairs[0][0];
        for (const auto& [u, deg] : out_deg) {
            if (deg - in_deg[u] == 1) {
                start = u;
                break;
            }
        }

        // Hierholzer's algorithm (iterative)
        vector<int> path;
        stack<int> st;
        st.push(start);

        while (!st.empty()) {
            int u = st.top();
            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                st.push(v);
            } else {
                path.push_back(u);
                st.pop();
            }
        }

        reverse(path.begin(), path.end());

        // Reconstruct pairs from the ordered node path
        vector<vector<int>> result;
        result.reserve(pairs.size());
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            result.push_back({path[i], path[i + 1]});
        }

        return result;
    }
};
