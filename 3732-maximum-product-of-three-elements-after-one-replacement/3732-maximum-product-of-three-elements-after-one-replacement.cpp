class Solution {
public:
    long long maxProduct(vector<int>& nums) {

        long long maxAbs1 = 0, maxAbs2 = 0;

        long long max1 = LLONG_MIN;
        long long max2 = LLONG_MIN;
        long long max3 = LLONG_MIN;

        long long min1 = LLONG_MAX;
        long long min2 = LLONG_MAX;

        int n = nums.size();

        for(int x : nums) {

            long long v = x;
            long long av = (v < 0 ? -v : v);

            // Find two largest absolute values
            if(av > maxAbs1) {
                maxAbs2 = maxAbs1;
                maxAbs1 = av;
            }
            else if(av > maxAbs2) {
                maxAbs2 = av;
            }

            // Find three largest original values
            if(v >= max1) {
                max3 = max2;
                max2 = max1;
                max1 = v;
            }
            else if(v >= max2) {
                max3 = max2;
                max2 = v;
            }
            else if(v > max3) {
                max3 = v;
            }

            // Find two smallest original values
            if(v <= min1) {
                min2 = min1;
                min1 = v;
            }
            else if(v < min2) {
                min2 = v;
            }
        }

        // Case 1: Product containing replacement
        long long ans = maxAbs1 * maxAbs2 * 100000LL;

        // Case 2: Product without replacement
        if(n >= 4) {

            long long p1 = max1 * max2 * max3;

            long long p2 = max1 * min1 * min2;

            ans = max(ans, max(p1, p2));
        }

        return ans;
    }
};