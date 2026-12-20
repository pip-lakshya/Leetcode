#include <vector>
#include <stack>

using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        auto sumContributions = [&](bool isMax) -> long long {
            vector<int> prevBound(n, -1);
            vector<int> nextBound(n, n);
            stack<int> st;

            for (int i = 0; i < n; ++i) {
                while (!st.empty() && (isMax ? nums[st.top()] <= nums[i] : nums[st.top()] >= nums[i])) {
                    nextBound[st.top()] = i;
                    st.pop();
                }
                prevBound[i] = st.empty() ? -1 : st.top();
                st.push(i);
            }

            long long total = 0;
            for (int i = 0; i < n; ++i) {
                long long left = i - prevBound[i];
                long long right = nextBound[i] - i;
                total += static_cast<long long>(nums[i]) * left * right;
            }
            return total;
        };

        return sumContributions(true) - sumContributions(false);
    }
};
