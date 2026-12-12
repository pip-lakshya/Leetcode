#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        
        // Cast to long long before multiplying to prevent 32-bit integer overflow
        long long p1 = abs(1LL * nums[0] * nums[1]);
        long long p2 = abs(1LL * nums[n - 1] * nums[n - 2]);
        long long p3 = abs(1LL * nums[0] * nums[n - 1]);
        
        long long max_pair_abs = max({p1, p2, p3});
        
        return max_pair_abs * 100000LL;
    }
};
