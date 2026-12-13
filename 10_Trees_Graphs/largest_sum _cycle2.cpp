

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

long long largestSumCycle(int N, vector<int>& edges) {

    vector<int> vis(N, 0);
    long long ans = -1;

    for (int i = 0; i < N; i++) {

        if (vis[i]) continue;

        unordered_map<int, int> path;

        int node = i;
        int step = 0;

        while (node != -1 && !vis[node]) {
            vis[node] = 1;
            path[node] = step++;

            node = edges[node];
        }

        if (node != -1 && path.find(node) != path.end()) {

            long long sum = 0;

            for (auto& [v, pos] : path) {
                if (pos >= path[node]) {
                    sum += v;
                }
            }

            ans = max(ans, sum);
        }
    }

    return ans;
}

int main() {

    int N;
    cin >> N;

    vector<int> edges(N);

    for (int i = 0; i < N; i++) {
        cin >> edges[i];
    }

    cout << largestSumCycle(N, edges) << endl;

    return 0;
}
