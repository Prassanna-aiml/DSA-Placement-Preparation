#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
public:
    int safeViewPoints(int N, int M, int k, vector<int>& Arr1, vector<vector<int>>& Arr2) {

        vector<vector<int>> adj(N + 1);

        // Build adjacency list
        for (int i = 0; i < k; i++) {
            int u = Arr2[i][0];
            int v = Arr2[i][1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        // {node, parent, consecutive dangerous count}
        vector<array<int, 3>> st;
        st.reserve(N);

        st.push_back({1, 0, Arr1[0]});

        int ans = 0;

        while (!st.empty()) {

            auto [node, parent, count] = st.back();
            st.pop_back();

            // Reject invalid paths
            if (count > M)
                continue;

            // Check whether current node is a leaf
            bool leaf = true;

            for (int next : adj[node]) {
                if (next != parent) {
                    leaf = false;
                    break;
                }
            }

            if (leaf) {
                ans++;
                continue;
            }

            // Explore children
            for (int next : adj[node]) {

                if (next == parent)
                    continue;

                int newCount = (Arr1[next - 1] == 1)
                               ? count + 1
                               : 0;

                // Push only valid paths
                if (newCount <= M) {
                    st.push_back({next, node, newCount});
                }
            }
        }

        return ans;
    }
};

int main() {

    int N, M, k;

    cin >> N;
    cin >> M;
    cin >> k;

    vector<int> Arr1(N);

    // Read node values
    for (int i = 0; i < N; i++) {
        cin >> Arr1[i];
    }

    vector<vector<int>> Arr2(k, vector<int>(2));

    // Read tree edges
    for (int i = 0; i < k; i++) {
        cin >> Arr2[i][0] >> Arr2[i][1];
    }

    Solution obj;

    int result = obj.safeViewPoints(N, M, k, Arr1, Arr2);

    cout << result << endl;

    return 0;
}
