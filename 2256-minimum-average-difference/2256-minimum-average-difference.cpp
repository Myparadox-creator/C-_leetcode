class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {

        int n = nums.size();

        long long totalSum = 0;

        // Calculate total sum
        for (int x : nums) {
            totalSum += x;
        }

        long long leftSum = 0;
        long long minDiff = LLONG_MAX;

        int ans = 0;

        for (int i = 0; i < n; i++) {

            // Maintain prefix sum
            leftSum += nums[i];

            // Calculate left average
            long long leftAvg = leftSum / (i + 1LL);

            // Calculate right sum
            long long rightSum = totalSum - leftSum;

            // Calculate right average
            long long rightAvg = 0;

            if (i != n - 1) {
                rightAvg = rightSum / (n - i - 1LL);
            }

            // Calculate absolute difference
            long long diff;

            if (leftAvg > rightAvg) {
                diff = leftAvg - rightAvg;
            } else {
                diff = rightAvg - leftAvg;
            }

            // Update minimum difference
            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};