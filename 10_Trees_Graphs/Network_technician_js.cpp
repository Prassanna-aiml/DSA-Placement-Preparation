
#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int nearest_meeting_cell(vector<int>& edges, int c1, int c2) {
    int n = edges.size();

    vector<int> dist1(n, -1), dist2(n, -1);

    auto complete = [&](int start, vector<int>& dist) {
        int current = start;
        int d = 0;

        while (current != -1 && dist[current] == -1) {
            dist[current] = d;
            d += 1;
            current = edges[current];
        }
    };

    complete(c1, dist1);
    complete(c2, dist2);

    int ans = -1;
    int minDist = INT_MAX;

    for (int i = 0; i < n; i++) {
        if (dist1[i] != -1 && dist2[i] != -1) {
            int cur = max(dist1[i], dist2[i]);

            if (cur < minDist) {
                minDist = cur;
                ans = i;
            }
        }
    }

    return ans;
}

int main() {
    int n;
    cin >> n;

    vector<int> edges(n);

    for (int i = 0; i < n; i++) {
        cin >> edges[i];
    }

    int c1, c2;
    cin >> c1 >> c2;

    cout << nearest_meeting_cell(edges, c1, c2);

    return 0;
}
