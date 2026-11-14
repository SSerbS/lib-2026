#include <iostream>
#include <vector>
#include <queue>
#include <tuple>

using namespace std;

const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, d;
    if (!(cin >> n >> m >> d)) return 0;

    vector<int> has_debt(n + 1, 0);
    for (int i = 0; i < d; ++i) {
        int c;
        cin >> c;
        has_debt[c] = 1;
    }

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<pair<int, int>> dist(n + 1, {INF, INF});
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;

    dist[1] = {has_debt[1], 0};
    pq.push({has_debt[1], 0, 1});

    while (!pq.empty()) {
        auto [debts, edges, u] = pq.top();
        pq.pop();

        if (make_pair(debts, edges) > dist[u]) continue;

        for (int v : adj[u]) {
            pair<int, int> nxt = {debts + has_debt[v], edges + 1};
            if (nxt < dist[v]) {
                dist[v] = nxt;
                pq.push({nxt.first, nxt.second, v});
            }
        }
    }

    cout << dist[n].first << " " << dist[n].second << "\n";

    return 0;
}
