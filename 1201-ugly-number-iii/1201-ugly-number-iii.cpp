#include <numeric>

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long A = a, B = b, C = c;
        long long ab = std::lcm(A, B);
        long long bc = std::lcm(B, C);
        long long ac = std::lcm(A, C);
        long long abc = std::lcm(A, bc);
        
        long long left = 1, right = 2e9;
        
        while (left < right) {
            long long mid = left + (right - left) / 2;
            long long count = (mid / A) + (mid / B) + (mid / C)
                            - (mid / ab) - (mid / bc) - (mid / ac)
                            + (mid / abc);
            
            if (count < n) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }
        
        return static_cast<int>(left);
    }
};
