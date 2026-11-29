class Solution {
public:

    // BFS to find all people connected to a given person
    vector<bool> bfs(int start, vector<vector<int>>& graph, int n) {

        vector<bool> visited(n, false);

        queue<int> q;

        q.push(start);
        visited[start] = true;

        while (!q.empty()) {

            int node = q.front();
            q.pop();

            for (int neighbour : graph[node]) {

                if (!visited[neighbour]) {

                    visited[neighbour] = true;
                    q.push(neighbour);
                }
            }
        }

        return visited;
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {

        vector<vector<int>> graph(n);

        vector<bool> ans;

        // Process every friend request
        for (auto &request : requests) {

            int u = request[0];
            int v = request[1];

            // Find the connected component of u
            vector<bool> compU = bfs(u, graph, n);

            // If u and v are already connected, accept
            if (compU[v]) {

                ans.push_back(true);
                continue;
            }

            // Find the connected component of v
            vector<bool> compV = bfs(v, graph, n);

            bool valid = true;

            // Check every restriction
            for (auto &r : restrictions) {

                int x = r[0];
                int y = r[1];

                // Check whether merging the components
                // would violate a restriction
                if ((compU[x] && compV[y]) ||
                    (compU[y] && compV[x])) {

                    valid = false;
                    break;
                }
            }

            // Accept or reject the request
            if (valid) {

                graph[u].push_back(v);
                graph[v].push_back(u);

                ans.push_back(true);
            }
            else {

                ans.push_back(false);
            }
        }

        return ans;
    }
};