class Solution {
public:
    int minDeletion(string s, int k) {

        unordered_map<char, int> mp;

        // Count frequency of each character
        for (char c : s) {
            mp[c]++;
        }

        vector<int> freq;

        // Store frequencies
        for (auto it : mp) {
            freq.push_back(it.second);
        }

        int n = freq.size();

        int ans = s.size();

        // Generate all possible combinations
        for (int mask = 0; mask < (1 << n); mask++) {

            int removed = __builtin_popcount(mask);

            int remaining = n - removed;

            // Check if distinct characters are at most k
            if (remaining <= k) {

                int deletions = 0;

                // Calculate total deletions
                for (int i = 0; i < n; i++) {

                    if (mask & (1 << i)) {
                        deletions += freq[i];
                    }
                }

                ans = min(ans, deletions);
            }
        }

        return ans;
    }
};