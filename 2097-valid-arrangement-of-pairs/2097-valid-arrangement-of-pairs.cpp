class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> degree;

        int n = pairs.size();

        // Reserve memory to reduce rehashing
        adj.reserve(2 * n);
        degree.reserve(2 * n);

        // Step 1: Build graph and calculate degree difference
        for (auto &p : pairs) {

            int u = p[0];
            int v = p[1];

            adj[u].push_back(v);

            degree[u]++;
            degree[v]--;
        }

        // Step 2: Find starting node
        int start = pairs[0][0];

        for (auto &it : degree) {

            if (it.second == 1) {
                start = it.first;
                break;
            }
        }

        // Step 3: Hierholzer's Algorithm
        vector<int> st;
        vector<vector<int>> ans;

        st.reserve(n + 1);
        ans.reserve(n);

        st.push_back(start);

        while (!st.empty()) {

            int node = st.back();

            if (!adj[node].empty()) {

                int next = adj[node].back();

                adj[node].pop_back();

                st.push_back(next);
            }
            else {

                st.pop_back();

                if (!st.empty()) {
                    ans.push_back({st.back(), node});
                }
            }
        }

        // Step 4: Reverse the answer
        reverse(ans.begin(), ans.end());

        return ans;
    }
};