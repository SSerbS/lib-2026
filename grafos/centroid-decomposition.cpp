#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const int INF = 1e9;

// ============================================================================
// 1. CENTROID TREE (Queries Online de Distancia na Arvore) - Build O(N log N)
// ============================================================================
// Guarda para cada no 'u' seus O(log N) ancestrais na Centroid Tree junto com a
// distancia real na arvore original -> dispensa LCA externo!
// Exemplo pronto: pintar um no de vermelho e consultar menor distancia ate um vermelho.
struct CentroidTree {
    int V;
    vector<vector<int>> adj;
    vector<int> sz, cpar, best;
    vector<char> removed;
    vector<vector<pair<int, int>>> anc; // anc[u] = lista de {centroid_ancestral, dist(u, c)}

    CentroidTree(int n_max)
        : V(n_max + 1), adj(V), sz(V, 0), cpar(V, -1), best(V, INF), removed(V, 0), anc(V) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int get_sz(int u, int p) {
        sz[u] = 1;
        for (int v : adj[u]) {
            if (v != p && !removed[v]) sz[u] += get_sz(v, u);
        }
        return sz[u];
    }

    int get_centroid(int u, int p, int tot) {
        for (int v : adj[u]) {
            if (v != p && !removed[v] && sz[v] * 2 > tot) {
                return get_centroid(v, u, tot);
            }
        }
        return u;
    }

    void collect_dist(int u, int p, int d, int c) {
        anc[u].emplace_back(c, d);
        for (int v : adj[u]) {
            if (v != p && !removed[v]) collect_dist(v, u, d + 1, c);
        }
    }

    int decompose(int entry, int p = -1) {
        int c = get_centroid(entry, -1, get_sz(entry, -1));
        cpar[c] = p;
        collect_dist(c, -1, 0, c);
        removed[c] = 1;
        for (int v : adj[c]) {
            if (!removed[v]) decompose(v, c);
        }
        return c;
    }

    // Ativa/pinta o vertice 'u' em O(log N)
    void activate(int u) {
        for (auto [c, d] : anc[u]) best[c] = min(best[c], d);
    }

    // Menor distancia de 'u' ate algum vertice ativo em O(log N) (INF se nenhum ativo)
    int query_nearest(int u) const {
        int ans = INF;
        for (auto [c, d] : anc[u]) ans = min(ans, best[c] + d);
        return ans;
    }
};

// ============================================================================
// 2. CENTROID D&C OFFLINE (Contar caminhos de comprimento exato K) - O(N log N)
// ============================================================================
// Padrao classico para contar caminhos que passam pelo centroid 'c':
// para cada subarvore filha, PRIMEIRO consulta cnt[K - d] e DEPOIS insere cnt[d]++.
ll count_paths_length_k(int n, const vector<vector<int>>& adj, int K, int root = 1) {
    if (K == 0) return n;
    if (K >= n) return 0;
    int V = adj.size();
    vector<int> sz(V, 0), cnt(n + 1, 0);
    vector<char> removed(V, 0);
    ll ans = 0;

    auto get_sz = [&](auto& self, int u, int p) -> int {
        sz[u] = 1;
        for (int v : adj[u]) if (v != p && !removed[v]) sz[u] += self(self, v, u);
        return sz[u];
    };

    auto get_centroid = [&](auto& self, int u, int p, int tot) -> int {
        for (int v : adj[u]) {
            if (v != p && !removed[v] && sz[v] * 2 > tot) return self(self, v, u, tot);
        }
        return u;
    };

    vector<int> sub_depths;
    auto get_depths = [&](auto& self, int u, int p, int d) -> void {
        if (d > K) return; // Poda importante!
        sub_depths.push_back(d);
        for (int v : adj[u]) if (v != p && !removed[v]) self(self, v, u, d + 1);
    };

    auto solve = [&](auto& self, int entry) -> void {
        int c = get_centroid(get_centroid, entry, -1, get_sz(get_sz, entry, -1));
        removed[c] = 1;

        cnt[0] = 1;
        int max_d = 0;

        for (int v : adj[c]) {
            if (removed[v]) continue;
            sub_depths.clear();
            get_depths(get_depths, v, c, 1);

            for (int d : sub_depths) ans += cnt[K - d];
            for (int d : sub_depths) {
                cnt[d]++;
                max_d = max(max_d, d);
            }
        }

        // Limpa APENAS ate max_d (nunca use memset(cnt, 0) aqui para nao virar O(N^2)!)
        fill(cnt.begin(), cnt.begin() + max_d + 1, 0);

        for (int v : adj[c]) {
            if (!removed[v]) self(self, v);
        }
    };

    solve(solve, root);
    return ans;
}
