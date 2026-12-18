#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> pref_nums(n), pref_cost(n);
        
        pref_nums[0] = nums[0];
        pref_cost[0] = cost[0];
        for (int i = 1; i < n; ++i) {
            pref_nums[i] = pref_nums[i - 1] + nums[i];
            pref_cost[i] = pref_cost[i - 1] + cost[i];
        }

        long long total_cost = pref_cost[n - 1];
        vector<long long> dp(n + 1, LLONG_MAX);
        dp[n] = 0;

        for (int i = n - 1; i >= 0; --i) {
            long long prev_cost = (i > 0) ? pref_cost[i - 1] : 0;
            long long rem_cost = total_cost - prev_cost;
            long long k_penalty = 1LL * k * rem_cost;

            for (int r = i; r < n; ++r) {
                long long cur = pref_nums[r] * (pref_cost[r] - prev_cost) 
                              + k_penalty 
                              + dp[r + 1];
                dp[i] = min(dp[i], cur);
            }
        }

        return dp[0];
    }
};
