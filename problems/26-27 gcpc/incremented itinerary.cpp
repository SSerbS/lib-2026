#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
        edges[i] = {u, v};
    }

    auto bfs = [&](int src) {
        vector<int> d(n + 1, -1);
        queue<int> q;
        d[src] = 0;
        q.push(src);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (d[v] == -1) {
                    d[v] = d[u] + 1;
                    q.push(v);
                }
            }
        }
        return d;
    };

    auto d1 = bfs(1);
    auto dn = bfs(n);
    int D = d1[n];

    for (auto [u, v] : edges) {
        if (d1[u] != -1 && d1[u] == d1[v]) {
            if ((dn[v] != -1 && d1[u] + dn[v] == D) ||
                (dn[u] != -1 && d1[v] + dn[u] == D)) {
                cout << "possible\n";
                return 0;
            }
        }
    }
    cout << "impossible\n";
    return 0;
}
