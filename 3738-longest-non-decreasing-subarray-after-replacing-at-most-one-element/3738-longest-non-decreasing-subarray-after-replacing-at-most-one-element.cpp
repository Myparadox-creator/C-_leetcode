class Solution {
public:
    int longestSubarray(vector<int>& nums) {

        int n = nums.size();

        vector<int> left(n, 1);
        vector<int> right(n, 1);

        // Step 1: Calculate prefix lengths
        for(int i = 1; i < n; i++) {

            if(nums[i] >= nums[i-1]) {
                left[i] = left[i-1] + 1;
            }
        }

        // Step 2: Calculate suffix lengths
        for(int i = n-2; i >= 0; i--) {

            if(nums[i] <= nums[i+1]) {
                right[i] = right[i+1] + 1;
            }
        }

        // Step 3: Find the maximum existing length
        int ans = *max_element(left.begin(), left.end());

        // We can extend an existing subarray by replacing
        // one element just outside it.
        ans = min(n, ans + 1);

        // Step 4: Try connecting left and right subarrays
        for(int i = 1; i < n-1; i++) {

            if(nums[i-1] <= nums[i+1]) {

                int length = left[i-1] + 1 + right[i+1];

                ans = max(ans, length);
            }
        }

        return ans;
    }
};