#include <bits/stdc++.h>
using namespace std;

const long long NEG_INF = -4e18;

struct Node {
    long long pass = 0, up = 0, down = 0, best = 0;
};

struct SegTree {
    int n = 0;
    vector<Node> t;
    vector<long long> edge_w; // edge_w[i] = peso da aresta entre i e i+1

    void init(const vector<long long>& w) {
        n = (int)w.size();
        edge_w = w;
        t.assign(4 * n + 4, Node());
    }

    Node merge_node(const Node& A, const Node& B, long long w) {
        Node res;
        res.pass = (A.pass >= 0 && B.pass >= 0) ? (A.pass + w + B.pass) : NEG_INF;
        res.up = A.up;
        if (A.pass >= 0) res.up = max(res.up, A.pass + w + B.up);
        res.down = B.down;
        if (B.pass >= 0) res.down = max(res.down, B.pass + w + A.down);
        res.best = max({A.best, B.best, A.down + w + B.up});
        return res;
    }

    void update(int idx, int l, int r, int pos, const Node& val) {
        if (l == r) {
            t[idx] = val;
            return;
        }
        int mid = (l + r) / 2;
        if (pos <= mid) update(2 * idx, l, mid, pos, val);
        else update(2 * idx + 1, mid + 1, r, pos, val);
        t[idx] = merge_node(t[2 * idx], t[2 * idx + 1], edge_w[mid]);
    }

    Node query(int idx, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return t[idx];
        int mid = (l + r) / 2;
        if (qr <= mid) return query(2 * idx, l, mid, ql, qr);
        if (ql > mid) return query(2 * idx + 1, mid + 1, r, ql, qr);
        return merge_node(query(2 * idx, l, mid, ql, qr),
                          query(2 * idx + 1, mid + 1, r, ql, qr),
                          edge_w[mid]);
    }
};

struct DSU {
    vector<int> p;
    DSU(int n) : p(n + 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<vector<pair<int, long long>>> adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    vector<int> par(N + 1, 0), dep(N + 1, 0);
    vector<long long> up_w(N + 1, 0);
    vector<int> order;
    order.reserve(N);
    order.push_back(1);
    for (int i = 0; i < N; i++) {
        int u = order[i];
        for (auto [v, w] : adj[u]) {
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            up_w[v] = w;
            order.push_back(v);
        }
    }

    int M;
    cin >> M;
    vector<pair<int, int>> paints(M);
    for (int i = 0; i < M; i++) cin >> paints[i].first >> paints[i].second;

    vector<int> col(N + 1, 0);
    DSU dsu(N);
    for (int i = M - 1; i >= 0; i--) {
        int u = dsu.find(paints[i].first);
        int v = dsu.find(paints[i].second);
        while (u != v) {
            if (dep[u] < dep[v]) swap(u, v);
            col[u] = i + 1;
            dsu.p[u] = dsu.find(par[u]);
            u = dsu.p[u];
        }
    }

    // Filhos de mesma cor para cada no (nao-raiz) e agrupamento por cor nas raizes
    vector<vector<int>> same_ch(N + 1);
    vector<map<int, vector<int>>> root_groups(N + 1);
    vector<int> comp_root(N + 1, 0);

    for (int u : order) {
        if (u == 1 || col[u] == 0) continue;
        int p = par[u];
        if (col[p] == col[u]) {
            same_ch[p].push_back(u);
            comp_root[u] = comp_root[p];
        } else {
            root_groups[p][col[u]].push_back(u);
            comp_root[u] = p;
        }
    }

    // HLD sobre os nos pintados (floresta de subarvores enraizadas nos filhos diretos de comp_root)
    vector<int> sz(N + 1, 0), heavy(N + 1, -1);
    for (int i = N - 1; i >= 0; i--) {
        int u = order[i];
        if (col[u] == 0) continue;
        sz[u] = 1;
        int mx = 0;
        for (int v : same_ch[u]) {
            sz[u] += sz[v];
            if (sz[v] > mx) {
                mx = sz[v];
                heavy[u] = v;
            }
        }
    }

    vector<int> head(N + 1, 0), tail(N + 1, 0), pos(N + 1, -1);
    vector<long long> seg_w;
    int cur_pos = 0;
    for (int u : order) {
        if (col[u] == 0) continue;
        bool is_top = (col[par[u]] != col[u]) || (heavy[par[u]] != u);
        if (is_top) {
            int last = u;
            for (int v = u; v != -1; v = heavy[v]) {
                head[v] = u;
                pos[v] = cur_pos++;
                seg_w.push_back(heavy[v] != -1 ? up_w[heavy[v]] : 0);
                last = v;
            }
            for (int v = u; v != -1; v = heavy[v]) tail[v] = last;
        }
    }

    SegTree st;
    if (cur_pos > 0) st.init(seg_w);

    vector<multiset<long long>> light_down(N + 1), light_best(N + 1);
    vector<uint8_t> blocked(N + 1, 0);

    // Estruturas para raizes de componentes monocromaticas
    struct GroupData {
        multiset<long long> branches;
    };
    vector<unordered_map<int, GroupData>> r_groups(N + 1);
    vector<multiset<long long>> r_pairs(N + 1), r_singles(N + 1);
    multiset<long long> global_ans;
    global_ans.insert(0);

    auto get_max = [](const multiset<long long>& ms) -> long long {
        return ms.empty() ? 0 : *ms.rbegin();
    };
    auto get_top2_sum = [](const multiset<long long>& ms) -> long long {
        if (ms.empty()) return 0;
        auto it = ms.rbegin();
        long long s = *it;
        if (ms.size() >= 2) {
            ++it;
            s += *it;
        }
        return s;
    };

    auto make_leaf = [&](int u) -> Node {
        long long d1 = 0, d2 = 0;
        if (!light_down[u].empty()) {
            auto it = light_down[u].rbegin();
            d1 = *it;
            if (light_down[u].size() >= 2) d2 = *next(it);
        }
        long long lb = get_max(light_best[u]);
        if (!blocked[u]) return {0, d1, d1, max(lb, d1 + d2)};
        return {NEG_INF, 0, 0, max(lb, d1)};
    };

    auto remove_root_contrib = [&](int r) {
        if (r_pairs[r].empty()) return;
        long long val = blocked[r] ? get_max(r_singles[r]) : get_max(r_pairs[r]);
        global_ans.erase(global_ans.find(val));
    };
    auto add_root_contrib = [&](int r) {
        if (r_pairs[r].empty()) return;
        long long val = blocked[r] ? get_max(r_singles[r]) : get_max(r_pairs[r]);
        global_ans.insert(val);
    };

    // Inicializacao bottom-up
    vector<Node> chain_res(N + 1);
    for (int i = N - 1; i >= 0; i--) {
        int u = order[i];
        if (col[u] == 0) continue;
        st.update(1, 0, cur_pos - 1, pos[u], make_leaf(u));
        if (head[u] == u) {
            Node res = st.query(1, 0, cur_pos - 1, pos[u], pos[tail[u]]);
            chain_res[u] = res;
            int p = par[u];
            if (col[p] == col[u]) {
                light_down[p].insert(res.up + up_w[u]);
                light_best[p].insert(res.best);
            } else {
                global_ans.insert(res.best);
                r_groups[p][col[u]].branches.insert(res.up + up_w[u]);
            }
        }
    }

    for (int r = 1; r <= N; r++) {
        for (auto& [c, gd] : r_groups[r]) {
            r_pairs[r].insert(get_top2_sum(gd.branches));
            r_singles[r].insert(get_max(gd.branches));
        }
        add_root_contrib(r);
    }

    auto update_painted_node = [&](int u) {
        while (true) {
            int h = head[u];
            int p = par[h];
            Node old_res = chain_res[h];
            st.update(1, 0, cur_pos - 1, pos[u], make_leaf(u));
            Node new_res = st.query(1, 0, cur_pos - 1, pos[h], pos[tail[h]]);
            chain_res[h] = new_res;

            if (col[p] == col[h]) {
                light_down[p].erase(light_down[p].find(old_res.up + up_w[h]));
                light_best[p].erase(light_best[p].find(old_res.best));
                light_down[p].insert(new_res.up + up_w[h]);
                light_best[p].insert(new_res.best);
                u = p;
            } else {
                global_ans.erase(global_ans.find(old_res.best));
                global_ans.insert(new_res.best);

                remove_root_contrib(p);
                auto& gd = r_groups[p][col[h]];
                r_pairs[p].erase(r_pairs[p].find(get_top2_sum(gd.branches)));
                r_singles[p].erase(r_singles[p].find(get_max(gd.branches)));

                gd.branches.erase(gd.branches.find(old_res.up + up_w[h]));
                gd.branches.insert(new_res.up + up_w[h]);

                r_pairs[p].insert(get_top2_sum(gd.branches));
                r_singles[p].insert(get_max(gd.branches));
                add_root_contrib(p);
                break;
            }
        }
    };

    cout << *global_ans.rbegin();
    int Q;
    cin >> Q;
    while (Q--) {
        int u;
        cin >> u;
        remove_root_contrib(u);
        blocked[u] ^= 1;
        add_root_contrib(u);
        if (col[u] != 0) update_painted_node(u);
        cout << ' ' << *global_ans.rbegin();
    }
    cout << '\n';
    return 0;
}
