#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        // left[i]: length of longest arithmetic subarray ending at i
        vector<int> left(n, 1);
        left[1] = 2;
        for (int i = 2; i < n; ++i) {
            if ((long long)nums[i] - nums[i - 1] == (long long)nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }

        // right[i]: length of longest arithmetic subarray starting at i
        vector<int> right(n, 1);
        right[n - 2] = 2;
        for (int i = n - 3; i >= 0; --i) {
            if ((long long)nums[i + 1] - nums[i] == (long long)nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        int ans = 0;

        // Case 1: Extend an existing arithmetic run by 1
        for (int i = 0; i < n; ++i) {
            ans = max(ans, min(n, left[i] + 1));
            ans = max(ans, min(n, right[i] + 1));
        }

        // Case 2: Replace nums[i] to bridge nums[i - 1] and nums[i + 1]
        for (int i = 1; i < n - 1; ++i) {
            long long diff = (long long)nums[i + 1] - nums[i - 1];
            if (diff % 2 == 0) {
                long long d = diff / 2;
                int l_len = (i >= 2 && (long long)nums[i - 1] - nums[i - 2] == d) ? left[i - 1] : 1;
                int r_len = (i + 2 < n && (long long)nums[i + 2] - nums[i + 1] == d) ? right[i + 1] : 1;
                ans = max(ans, l_len + 1 + r_len);
            }
        }

        return ans;
    }
};
