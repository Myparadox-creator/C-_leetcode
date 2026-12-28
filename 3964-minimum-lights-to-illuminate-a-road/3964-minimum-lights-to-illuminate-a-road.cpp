class Solution {
public:
    int minLights(vector<int>& lights) {

        int n = lights.size();

        vector<int> diff(n + 1, 0);

        // Step 1: Mark coverage using difference array
        for (int i = 0; i < n; i++) {

            int v = lights[i];

            if (v > 0) {

                int left = max(0, i - v);
                int right = min(n, i + v + 1);

                diff[left]++;
                diff[right]--;
            }
        }

        // Step 2: Find uncovered segments
        int active = 0;
        int gap = 0;
        int ans = 0;

        for (int i = 0; i < n; i++) {

            active += diff[i];

            if (active == 0) {

                gap++;
            }
            else {

                ans += (gap + 2) / 3;
                gap = 0;
            }
        }

        // Handle the remaining uncovered segment
        ans += (gap + 2) / 3;

        return ans;
    }
};