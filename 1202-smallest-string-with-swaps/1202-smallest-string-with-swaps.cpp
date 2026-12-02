class Solution {
public:

    vector<int> parent;
    vector<int> size;

    // Find the parent of a node
    int find(int x) {

        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    // Connect two groups
    void unite(int a, int b) {

        a = find(a);
        b = find(b);

        if (a == b)
            return;

        // Union by size
        if (size[a] < size[b])
            swap(a, b);

        parent[b] = a;
        size[a] += size[b];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {

        int n = s.size();

        parent.resize(n);
        size.assign(n, 1);

        // Initially, every index is its own parent
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Step 1: Connect indices using DSU
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 2: Group indices having the same parent
        vector<vector<int>> groups(n);

        for (int i = 0; i < n; i++) {
            int root = find(i);
            groups[root].push_back(i);
        }

        // Step 3: Sort characters inside each group
        for (int i = 0; i < n; i++) {

            if (groups[i].empty())
                continue;

            vector<char> chars;

            // Collect characters
            for (int idx : groups[i]) {
                chars.push_back(s[idx]);
            }

            // Sort characters in ascending order
            sort(chars.begin(), chars.end());

            // Put sorted characters back
            for (int j = 0; j < groups[i].size(); j++) {
                s[groups[i][j]] = chars[j];
            }
        }

        return s;
    }
};