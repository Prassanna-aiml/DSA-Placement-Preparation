
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

long long largestSumCycle(int N, vector<int>& edges) {

    vector<int> visited(N, -1);
    long long ans = -1;

    for (int i = 0; i < N; i++) {

        if (visited[i] != -1)
            continue;

        int node = i;

        while (node != -1 && visited[node] == -1) {
            visited[node] = i;
            node = edges[node];
        }

        if (node != -1 && visited[node] == i) {

            long long sum = 0;
            int curr = node;

            // Calculate cycle sum
            while (true) {

                sum += curr;
                curr = edges[curr];

                if (curr == node)
                    break;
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
