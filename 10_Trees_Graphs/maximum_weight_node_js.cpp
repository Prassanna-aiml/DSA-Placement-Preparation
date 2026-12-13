

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int maximumWeightNode(int N, vector<int>& edges) {

    vector<long long> weight(N, 0);

    // Calculate incoming weight of every node
    for (int i = 0; i < N; i++) {
        if (edges[i] != -1) {
            weight[edges[i]] += i;
        }
    }

    // Find node with maximum weight
    int ans = 0;

    for (int i = 1; i < N; i++) {
        if (weight[i] > weight[ans]) {
            ans = i;
        }
    }

    return ans;
}

int main() {

    int N;
    cin >> N;

    vector<int> edges(N);

    // Input edges
    for (int i = 0; i < N; i++) {
        cin >> edges[i];
    }

    // Calculate and print maximum weight node
    cout << maximumWeightNode(N, edges) << endl;

    return 0;
}
