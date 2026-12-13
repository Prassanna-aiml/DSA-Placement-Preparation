#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int nearestMeetingCell(vector<int>& edges, int c1, int c2) {

    int n = edges.size();

    vector<int> d1(n, -1), d2(n, -1);

    // Calculate distances from a starting cell
    auto calculate = [&](int start, vector<int>& dist) {

        int node = start;
        int d = 0;

        while (node != -1 && dist[node] == -1) {
            dist[node] = d++;
            node = edges[node];
        }
    };

    calculate(c1, d1);
    calculate(c2, d2);

    int ans = -1;
    int minDist = INT_MAX;

    // Find the nearest common reachable cell
    for (int i = 0; i < n; i++) {

        if (d1[i] != -1 && d2[i] != -1) {

            int curr = max(d1[i], d2[i]);

            if (curr < minDist) {
                minDist = curr;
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

    cout << nearestMeetingCell(edges, c1, c2) << endl;

    return 0;
}