#include <bits/stdc++.h>
using namespace std;

// ============================================================================
// 1. EULER TOUR (Subarvore virando intervalo contiguo) - O(N)
// ============================================================================
// Subarvore de 'u' mapeada em:
// - Intervalo semi-aberto [tin[u], tout[u]) -> casa direto com a SegTree da lib!
// - Intervalo fechado     [tin[u], tout[u] - 1] -> para BIT / Prefix Sum.
struct EulerTour {
    int n, timer = 0;
    vector<int> tin, tout, ver, sz, big;

    EulerTour(int n, const vector<vector<int>>& adj, int root = 1)
        : n(n), tin(adj.size(), 0), tout(adj.size(), 0), ver(n), sz(adj.size(), 0), big(adj.size(), -1) {
        auto dfs = [&](auto& self, int u, int p) -> void {
            ver[timer] = u;
            tin[u] = timer++;
            sz[u] = 1;
            for (int v : adj[u]) {
                if (v == p) continue;
                self(self, v, u);
                sz[u] += sz[v];
                if (big[u] == -1 || sz[v] > sz[big[u]]) big[u] = v;
            }
            tout[u] = timer;
        };
        dfs(dfs, root, -1);
    }

    // Checa em O(1) se 'u' e ancestral de 'v' (u == v retorna true).
    bool is_ancestor(int u, int v) const {
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    }
};

// ============================================================================
// 2A. SMALL-TO-LARGE COM SET/MAP (Merge explicito) - O(N log^2 N)
// ============================================================================
// Exemplo classico: contar quantas cores distintas existem na subarvore de cada no.
vector<int> small_to_large_sets(const vector<vector<int>>& adj, const vector<int>& color, int root = 1) {
    vector<int> ans(adj.size(), 0);
    vector<set<int>> sub(adj.size());

    auto dfs = [&](auto& self, int u, int p) -> void {
        sub[u].insert(color[u]);
        for (int v : adj[u]) {
            if (v == p) continue;
            self(self, v, u);
            if (sub[u].size() < sub[v].size()) swap(sub[u], sub[v]); // O(1)
            for (int x : sub[v]) sub[u].insert(x);
            sub[v].clear(); // Libera memoria
        }
        ans[u] = sub[u].size();
    };
    dfs(dfs, root, -1);
    return ans;
}

// ============================================================================
// 2B. DSU ON TREE / SACK (Array de frequencia global) - O(N log N)
// ============================================================================
// Mais rapido que set/map quando queremos manter frequencias/contagens na subarvore.
// Basta adaptar add(u) e rem(u) para o problema (abaixo: cores distintas em [0..max_c]).
vector<int> dsu_on_tree(int n, const vector<vector<int>>& adj, const vector<int>& color, int max_c, int root = 1) {
    EulerTour et(n, adj, root);
    vector<int> freq(max_c + 1, 0), ans(adj.size(), 0);
    int distinct = 0;

    auto add = [&](int u) {
        if (++freq[color[u]] == 1) distinct++;
    };
    auto rem = [&](int u) {
        if (--freq[color[u]] == 0) distinct--;
    };

    auto dfs = [&](auto& self, int u, int p, bool keep) -> void {
        // 1. Resolve filhos leves e limpa a contribuicao deles
        for (int v : adj[u]) {
            if (v != p && v != et.big[u]) self(self, v, u, false);
        }
        // 2. Resolve o filho pesado mantendo sua contribuicao na estrutura global
        if (et.big[u] != -1) self(self, et.big[u], u, true);

        // 3. Adiciona o proprio 'u' e re-insere os filhos leves usando o Euler Tour
        add(u);
        for (int v : adj[u]) {
            if (v != p && v != et.big[u]) {
                for (int t = et.tin[v]; t < et.tout[v]; t++) add(et.ver[t]);
            }
        }

        // 4. Aqui a estrutura global contem EXATAMENTE a subarvore de 'u'!
        ans[u] = distinct;

        // 5. Se 'u' era filho leve do pai, limpa tudo em O(sz[u]) sem memset
        if (!keep) {
            for (int t = et.tin[u]; t < et.tout[u]; t++) rem(et.ver[t]);
        }
    };

    dfs(dfs, root, -1, false);
    return ans;
}
