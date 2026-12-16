
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

long long solve(int q, const vector<vector<int>>& a) {

    unordered_map<int, long long> fee;

    long long total = 0;

    for (int i = 0; i < q; i++) {

        int type = a[i][0];
        int u = a[i][1];
        int v = a[i][2];
        int x = a[i][3];

        if (type == 1) {

            while (u != v) {

                if (u > v) {
                    fee[u] += x;
                    u /= 2;
                }
                else {
                    fee[v] += x;
                    v /= 2;
                }
            }
        }

        else if (type == 2) {

            long long cost = 0;

            while (u != v) {

                if (u > v) {
                    auto it = fee.find(u);

                    if (it != fee.end())
                        cost += it->second;

                    u /= 2;
                }
                else {
                    auto it = fee.find(v);

                    if (it != fee.end())
                        cost += it->second;

                    v /= 2;
                }
            }

            total += cost;
        }
    }

    return total;
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    vector<vector<int>> a(q, vector<int>(4));

    for (int i = 0; i < q; i++) {
        for (int j = 0; j < 4; j++) {
            cin >> a[i][j];
        }
    }

    cout << solve(q, a) << '\n';

    return 0;
}
