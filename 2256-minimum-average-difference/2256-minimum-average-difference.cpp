class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {

        int n = nums.size();

        long long totalSum = 0;

        for (int x : nums) {
            totalSum += x;
        }

        long long leftSum = 0;
        long long minDiff = LLONG_MAX;

        int ans = 0;

        for (int i = 0; i < n; i++) {

            leftSum += nums[i];

            long long leftAvg = leftSum / (i + 1);

            long long rightAvg = 0;

            int rightCount = n - i - 1;

            if (rightCount > 0) {
                rightAvg = (totalSum - leftSum) / rightCount;
            }

            long long diff = leftAvg > rightAvg
                            ? leftAvg - rightAvg
                            : rightAvg - leftAvg;

            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }

            // Early termination
            if (minDiff == 0) {
                return ans;
            }
        }

        return ans;
    }
};