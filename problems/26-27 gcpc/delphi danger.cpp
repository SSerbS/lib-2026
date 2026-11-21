#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n + 1), sz(n + 1, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
    }
};

struct Edge { int u, v, t; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.t;

    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.t > b.t;
    });

    DSU dsu(n);
    vector<vector<int>> adj(n + 1);
    vector<int> color(n + 1, -1);
    long long total_risk = 0;

    for (int i = 0; i < m; ) {
        int j = i;
        while (j < m && edges[j].t == edges[i].t) j++;

        vector<int> touched;
        for (int k = i; k < j; k++) {
            int ru = dsu.find(edges[k].u);
            int rv = dsu.find(edges[k].v);
            if (ru == rv) {
                cout << "impossible\n";
                return 0;
            }
            if (adj[ru].empty()) touched.push_back(ru);
            if (adj[rv].empty()) touched.push_back(rv);
            adj[ru].push_back(rv);
            adj[rv].push_back(ru);
        }

        for (int start : touched) {
            if (color[start] != -1) continue;
            long long sum[2] = {0, 0};
            queue<int> q;
            color[start] = 0;
            q.push(start);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                sum[color[u]] += dsu.sz[u];
                for (int v : adj[u]) {
                    if (color[v] == -1) {
                        color[v] = color[u] ^ 1;
                        q.push(v);
                    } else if (color[v] == color[u]) {
                        cout << "impossible\n";
                        return 0;
                    }
                }
            }
            total_risk += min(sum[0], sum[1]);
        }

        for (int u : touched) {
            adj[u].clear();
            color[u] = -1;
        }
        for (int k = i; k < j; k++) {
            dsu.unite(edges[k].u, edges[k].v);
        }
        i = j;
    }

    cout << "possible\n" << total_risk << "\n";
    return 0;
}
