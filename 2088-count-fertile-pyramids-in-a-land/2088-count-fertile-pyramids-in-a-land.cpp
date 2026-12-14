#include <vector>
#include <algorithm>

using namespace std;

class Solution {
private:
    int countRegular(vector<vector<int>> dp) {
        int m = dp.size();
        int n = dp[0].size();
        int total = 0;

        // Traverse from the second-to-last row up to the top row
        for (int r = m - 2; r >= 0; --r) {
            for (int c = 1; c < n - 1; ++c) {
                if (dp[r][c] == 1) {
                    dp[r][c] = 1 + min({dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]});
                    // A pyramid of max height h contributes (h - 1) valid pyramids
                    total += dp[r][c] - 1;
                }
            }
        }
        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        // 1. Count regular pyramids
        int regularPyramids = countRegular(grid);
        
        // 2. Flip the grid upside down to count inverse pyramids
        reverse(grid.begin(), grid.end());
        int inversePyramids = countRegular(grid);
        
        return regularPyramids + inversePyramids;
    }
};
