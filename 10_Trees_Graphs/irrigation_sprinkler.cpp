#include <iostream>
#include <vector>
#include <unordered_map>
#include <climits>
using namespace std;

int solve(int W, int n, vector<int>& w, vector<int>& r) {

    int low = 1, high = W;
    int ans = W;

    while (low <= high) {

        int mid = low + (high - low) / 2;

        long long total = 0;

        for (int i = 0; i < n; i++) {

            long long uses = 1LL + (mid - 1) / r[i];

            total += uses * w[i];

            if (total >= W)
                break;
        }

        if (total >= W) {
            ans = mid;
            high = mid - 1;
        }
        else {
            low = mid + 1;
        }
    }

    return ans;
}

int main() {

    int W, n;
    cin >> W >> n;

    vector<int> w(n), r(n);

    // Input sprinkler water capacities
    for (int i = 0; i < n; i++) {
        cin >> w[i];
    }

    // Input sprinkler refill times
    for (int i = 0; i < n; i++) {
        cin >> r[i];
    }

    cout << solve(W, n, w, r) << endl;

    return 0;
}