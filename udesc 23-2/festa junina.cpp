#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<long long> c(m);
    for (int i = 0; i < m; ++i) {
        cin >> c[i];
    }

    sort(c.begin(), c.end());

    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    pq.push({c[0], 0});

    long long total_cost = 0;
    for (int step = 0; step < n; ++step) {
        auto [cost, idx] = pq.top();
        pq.pop();
        total_cost += cost;

        if (idx + 1 < m) {
            pq.push({cost + c[idx + 1], idx + 1});
            pq.push({cost - c[idx] + c[idx + 1], idx + 1});
        }
    }

    cout << total_cost << "\n";

    return 0;
}
