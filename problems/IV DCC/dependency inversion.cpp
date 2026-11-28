#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }

    // Tarjan para SCCs
    vector<int> tin(n + 1, 0), low(n + 1, 0), comp(n + 1, -1);
    vector<int> st;
    vector<char> in_st(n + 1, 0);
    int timer = 0, scc_cnt = 0;
    vector<vector<int>> sccs;

    auto dfs_scc = [&](auto &&self, int u) -> void {
        tin[u] = low[u] = ++timer;
        st.push_back(u);
        in_st[u] = 1;
        for (int v : adj[u]) {
            if (!tin[v]) {
                self(self, v);
                low[u] = min(low[u], low[v]);
            } else if (in_st[v]) {
                low[u] = min(low[u], tin[v]);
            }
        }
        if (low[u] == tin[u]) {
            sccs.emplace_back();
            while (true) {
                int v = st.back(); st.pop_back();
                in_st[v] = 0;
                comp[v] = scc_cnt;
                sccs.back().push_back(v);
                if (v == u) break;
            }
            scc_cnt++;
        }
    };

    for (int i = 1; i <= n; i++) {
        if (!tin[i]) dfs_scc(dfs_scc, i);
    }

    int target = -1, nontrivial = 0;
    for (int i = 0; i < scc_cnt; i++) {
        if ((int)sccs[i].size() >= 2) {
            target = i;
            nontrivial++;
        }
    }
    if (nontrivial == 0) {
        cout << 0 << '\n';
        return;
    }
    if (nontrivial >= 2) {
        cout << -1 << '\n';
        return;
    }

    // Acha um ciclo simples na SCC target
    vector<int> vis(n + 1, 0), path, cyc;
    auto find_cyc = [&](auto &&self, int u) -> bool {
        vis[u] = 1;
        path.push_back(u);
        for (int v : adj[u]) {
            if (comp[v] != target) continue;
            if (vis[v] == 1) {
                int pos = (int)path.size() - 1;
                while (path[pos] != v) pos--;
                for (int i = pos; i < (int)path.size(); i++) cyc.push_back(path[i]);
                return true;
            }
            if (vis[v] == 0 && self(self, v)) return true;
        }
        path.pop_back();
        vis[u] = 2;
        return false;
    };
    find_cyc(find_cyc, sccs[target][0]);

    int k = cyc.size();
    vector<int> idx(n + 1, -1);
    for (int i = 0; i < k; i++) idx[cyc[i]] = i;

    // Constrói H = C \ E(P) e ordenação topológica
    vector<int> indeg(n + 1, 0);
    vector<vector<int>> H(n + 1);
    for (int u : sccs[target]) {
        for (int v : adj[u]) {
            if (comp[v] != target) continue;
            if (idx[u] != -1 && idx[v] == (idx[u] + 1) % k) continue;
            H[u].push_back(v);
            indeg[v]++;
        }
    }

    queue<int> q;
    for (int u : sccs[target]) if (indeg[u] == 0) q.push(u);
    vector<int> topo;
    topo.reserve(sccs[target].size());
    while (!q.empty()) {
        int u = q.front(); q.pop();
        topo.push_back(u);
        for (int v : H[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }
    if (topo.size() != sccs[target].size()) {
        cout << -1 << '\n';
        return;
    }

    const int INF = 1e9;
    vector<int> maxTo(n + 1, -1), minTo(n + 1, INF), maxFrom(n + 1, -1);

    for (int i = (int)topo.size() - 1; i >= 0; i--) {
        int u = topo[i];
        for (int v : H[u]) {
            if (idx[v] != -1) {
                maxTo[u] = max(maxTo[u], idx[v]);
                minTo[u] = min(minTo[u], idx[v]);
            }
            maxTo[u] = max(maxTo[u], maxTo[v]);
            minTo[u] = min(minTo[u], minTo[v]);
        }
    }

    for (int u : topo) {
        for (int v : H[u]) {
            if (idx[u] != -1) maxFrom[v] = max(maxFrom[v], idx[u]);
            maxFrom[v] = max(maxFrom[v], maxFrom[u]);
        }
    }

    vector<int> bad(k + 1, 0);
    auto forbid = [&](int l, int r) {
        if (l <= r) { bad[l]++; bad[r + 1]--; }
    };
    for (int a = 0; a < k; a++) {
        int u = cyc[a];
        if (maxTo[u] > a) forbid(a, maxTo[u] - 1);
        if (minTo[u] < a) forbid(a, k - 1);
        if (maxFrom[u] > a) forbid(0, a - 1);
    }

    int cur = 0;
    for (int i = 0; i < k; i++) {
        cur += bad[i];
        if (cur == 0) {
            cout << 1 << '\n';
            cout << cyc[i] << ' ' << cyc[(i + 1) % k] << '\n';
            return;
        }
    }
    cout << -1 << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
