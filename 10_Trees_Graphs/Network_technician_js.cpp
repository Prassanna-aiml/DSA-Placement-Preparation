#include <iostream>
#include <vector>
#include <array>

using namespace std;

int safeViewPoints(int N, int M, int k,
                   vector<int>& Arr1,
                   vector<vector<int>>& Arr2) {

    // Build adjacency list
    vector<vector<int>> adj(N + 1);

    for (int i = 0; i < k; i++) {
        int u = Arr2[i][0];
        int v = Arr2[i][1];

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Stack: {node, parent, consecutive dangerous count}
    vector<array<int, 3>> st;
    st.reserve(N);

    // Start from root node 1
    st.push_back({1, 0, Arr1[0]});

    int ans = 0;

    while (!st.empty()) {

        auto [node, parent, count] = st.back();
        st.pop_back();

        // Reject invalid path
        if (count > M)
            continue;

        // Check whether current node is a leaf
        bool isLeaf = true;

        for (int next : adj[node]) {
            if (next != parent) {
                isLeaf = false;
                break;
            }
        }

        // Count valid leaf
        if (isLeaf) {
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

            if (newCount <= M) {
                st.push_back({next, node, newCount});
            }
        }
    }

    return ans;
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, k;
    cin >> N >> M >> k;

    vector<int> Arr1(N);

    for (int i = 0; i < N; i++) {
        cin >> Arr1[i];
    }

    vector<vector<int>> Arr2(k, vector<int>(2));

    for (int i = 0; i < k; i++) {
        cin >> Arr2[i][0] >> Arr2[i][1];
    }

    cout << safeViewPoints(N, M, k, Arr1, Arr2) << '\n';

    return 0;
}
