class Solution {
public:
    bool canMakeSubsequence(string s, string t) {

        int m = s.size();
        int n = t.size();

        if (m > n) return false;

        vector<int> pre(m, -1);
        vector<int> suf(m, -1);

        // Step 1: Build prefix array
        int j = 0;

        for (int i = 0; i < m; i++) {

            while (j < n && t[j] != s[i]) {
                j++;
            }

            if (j == n) break;

            pre[i] = j;
            j++;
        }

        // Step 2: Build suffix array
        j = n - 1;

        for (int i = m - 1; i >= 0; i--) {

            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j < 0) break;

            suf[i] = j;
            j--;
        }

        // Step 3: Try every index as replacement
        for (int i = 0; i < m; i++) {

            int left = (i == 0) ? -1 : pre[i - 1];

            int right = (i == m - 1) ? n : suf[i + 1];

            // Check whether a position exists between them
            if (left != -1 || i == 0) {

                if ((right != -1 || i == m - 1) &&
                    left + 1 < right) {

                    return true;
                }
            }
        }

        return false;
    }
};