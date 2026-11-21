#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<long long> total, active;
    vector<uint8_t> lazy;

    SegTree(int n = 0) : n(n), total(4 * n), active(4 * n), lazy(4 * n) {}

    void build(int idx, int l, int r, const vector<long long>& w) {
        if (l == r) {
            total[idx] = w[l];
            return;
        }
        int mid = (l + r) / 2;
        build(2 * idx, l, mid, w);
        build(2 * idx + 1, mid + 1, r, w);
        total[idx] = total[2 * idx] + total[2 * idx + 1];
    }

    void apply(int idx) {
        active[idx] = total[idx] - active[idx];
        lazy[idx] ^= 1;
    }

    void push(int idx) {
        if (lazy[idx]) {
            apply(2 * idx);
            apply(2 * idx + 1);
            lazy[idx] = 0;
        }
    }

    void update(int idx, int l, int r, int ql, int qr) {
        if (ql > r || qr < l) return;
        if (ql <= l && r <= qr) {
            apply(idx);
            return;
        }
        push(idx);
        int mid = (l + r) / 2;
        update(2 * idx, l, mid, ql, qr);
        update(2 * idx + 1, mid + 1, r, ql, qr);
        active[idx] = active[2 * idx] + active[2 * idx + 1];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;
    vector<vector<pair<int, long long>>> adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    vector<int> parent(N + 1), depth(N + 1), heavy(N + 1, -1), sz(N + 1);
    vector<long long> up_w(N + 1, 0);

    vector<int> order;
    order.reserve(N);
    order.push_back(1);
    for (int i = 0; i < N; i++) {
        int u = order[i];
        for (auto [v, w] : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            depth[v] = depth[u] + 1;
            up_w[v] = w;
            order.push_back(v);
        }
    }
    for (int i = N - 1; i >= 0; i--) {
        int u = order[i];
        sz[u] = 1;
        int max_sz = 0;
        for (auto [v, w] : adj[u]) {
            if (v == parent[u]) continue;
            sz[u] += sz[v];
            if (sz[v] > max_sz) {
                max_sz = sz[v];
                heavy[u] = v;
            }
        }
    }

    vector<int> head(N + 1), pos(N + 1);
    vector<long long> base_w(N);
    int cur_pos = 0;
    for (int u : order) {
        if (parent[u] == 0 || heavy[parent[u]] != u) {
            for (int v = u; v != -1; v = heavy[v]) {
                head[v] = u;
                pos[v] = cur_pos;
                base_w[cur_pos++] = up_w[v];
            }
        }
    }

    SegTree st(N);
    st.build(1, 0, N - 1, base_w);

    while (Q--) {
        int x, y;
        cin >> x >> y;
        while (head[x] != head[y]) {
            if (depth[head[x]] < depth[head[y]]) swap(x, y);
            st.update(1, 0, N - 1, pos[head[x]], pos[x]);
            x = parent[head[x]];
        }
        if (depth[x] > depth[y]) swap(x, y);
        if (x != y) {
            st.update(1, 0, N - 1, pos[x] + 1, pos[y]);
        }
        cout << st.active[1] << '\n';
    }
    return 0;
}
