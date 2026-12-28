
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // Mark coverage of existing bulbs
        for (int i = 0; i < n; i++) {
            if (lights[i] == 0) continue;

            int l = max(0, i - lights[i]);
            int r = min(n - 1, i + lights[i]);

            diff[l]++;
            diff[r + 1]--;
        }

        int ans = 0;
        int coverage = 0;

        for (int i = 0; i < n; i++) {
            coverage += diff[i];

            if (coverage == 0) {
                // Place an additional bulb at i+1,
                // or at i itself if i is the last position.
                ans++;
                coverage++;

                int r = min(n - 1, i + 2);
                diff[r + 1]--;
            }
        }

        return ans;
    }
};
