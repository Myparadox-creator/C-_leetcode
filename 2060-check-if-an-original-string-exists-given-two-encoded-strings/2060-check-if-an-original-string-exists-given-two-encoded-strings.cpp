class Solution {
public:
    struct StateHash {
        size_t operator()(const tuple<int, int, int>& t) const {
            auto [i, j, diff] = t;

            return hash<int>()(i) ^
                   (hash<int>()(j) << 1) ^
                   (hash<int>()(diff) << 2);
        }
    };

    bool possiblyEquals(string s1, string s2) {

        int n = s1.size();
        int m = s2.size();

        unordered_set<tuple<int, int, int>, StateHash> visited;

        function<bool(int, int, int)> dfs = [&](int i, int j, int diff) {

            if (i == n && j == m) {
                return diff == 0;
            }

            auto state = make_tuple(i, j, diff);

            // Already explored this state
            if (visited.count(state)) {
                return false;
            }

            // Process digits in s1
            if (i < n && isdigit(s1[i])) {

                int num = 0;

                for (int k = i; k < n && k < i + 3 && isdigit(s1[k]); k++) {

                    num = num * 10 + (s1[k] - '0');

                    if (dfs(k + 1, j, diff + num)) {
                        return true;
                    }
                }
            }

            // Process digits in s2
            if (j < m && isdigit(s2[j])) {

                int num = 0;

                for (int k = j; k < m && k < j + 3 && isdigit(s2[k]); k++) {

                    num = num * 10 + (s2[k] - '0');

                    if (dfs(i, k + 1, diff - num)) {
                        return true;
                    }
                }
            }

            // s1 has extra unknown characters
            if (diff > 0 && j < m && isalpha(s2[j])) {

                if (dfs(i, j + 1, diff - 1)) {
                    return true;
                }
            }

            // s2 has extra unknown characters
            if (diff < 0 && i < n && isalpha(s1[i])) {

                if (dfs(i + 1, j, diff + 1)) {
                    return true;
                }
            }

            // Both characters must match
            if (diff == 0 && i < n && j < m &&
                isalpha(s1[i]) && isalpha(s2[j])) {

                if (s1[i] == s2[j]) {

                    if (dfs(i + 1, j + 1, diff)) {
                        return true;
                    }
                }
            }

            // Remember this failed state
            visited.insert(state);

            return false;
        };

        return dfs(0, 0, 0);
    }
};