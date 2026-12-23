#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    long long appealSum(string s) {
        int n = s.length();
        // Stores the last seen index for each lowercase English letter
        vector<int> lastPos(26, -1);
        long long totalAppeal = 0;

        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            // Number of valid starting indices * number of valid ending indices
            long long leftChoices = i - lastPos[c];
            long long rightChoices = n - i;
            
            totalAppeal += leftChoices * rightChoices;
            
            // Update the last seen position of the current character
            lastPos[c] = i;
        }

        return totalAppeal;
    }
};