#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// ============================================================================
// 1. TEMPLATE UNIVERSAL DE REROOTING DP (SEM PRECISAR DE INVERSO!) - O(N)
// ============================================================================
// Calcula a resposta considerando CADA vertice como raiz da arvore.
// Usa prefixo + sufixo nos filhos, funcionando inclusive para max, min, gcd ou
// multiplicacao % MOD nao-primo (onde nao existe divisao/subtracao!).
//
// Basta definir os 4 blocos do problema:
// - Value:                    tipo do estado de uma subarvore.
// - identity():               elemento neutro de merge().
// - merge(a, b):              combina contribuicoes de dois vizinhos de 'u'.
// - lift(dp_v, u, v, w):      sobe o estado pronto 'dp_v' do vizinho 'v' pela aresta (u, v).
// - finalize(merged_all, u):  fecha o estado do no 'u' apos combinar vizinhos (ex: +1 no sz).
template <class Value, class EdgeW = ll>
vector<Value> rerooting_dp(
    int n,
    const vector<vector<pair<int, EdgeW>>>& adj, // Funciona 1-indexado [1..n] ou 0-indexado [0..n-1]
    auto identity,
    auto merge,
    auto lift,
    auto finalize,
    int root = 1
) {
    int V = adj.size();
    vector<Value> sub(V), ans(V);

    // 1o DFS: calcula DP classica de subarvore (olhando apenas para baixo)
    auto dfs_down = [&](auto& self, int u, int p) -> void {
        Value agg = identity();
        for (auto [v, w] : adj[u]) {
            if (v == p) continue;
            self(self, v, u);
            agg = merge(agg, lift(sub[v], u, v, w));
        }
        sub[u] = finalize(agg, u);
    };

    // 2o DFS: propaga a contribuicao de cima ('up_contrib' ja veio com lift aplicado!)
    auto dfs_up = [&](auto& self, int u, int p, Value up_contrib) -> void {
        int deg = 0;
        for (auto [v, _] : adj[u]) if (v != p) deg++;

        // Prefixo e sufixo das contribuicoes dos filhos de 'u'
        vector<Value> child_contrib;
        child_contrib.reserve(deg);
        vector<pair<int, EdgeW>> children;
        children.reserve(deg);

        for (auto [v, w] : adj[u]) {
            if (v == p) continue;
            children.emplace_back(v, w);
            child_contrib.push_back(lift(sub[v], u, v, w));
        }

        vector<Value> pref(deg + 1, identity()), suf(deg + 1, identity());
        for (int i = 0; i < deg; i++) pref[i + 1] = merge(pref[i], child_contrib[i]);
        for (int i = deg - 1; i >= 0; i--) suf[i] = merge(child_contrib[i], suf[i + 1]);

        // Resposta final com 'u' sendo a raiz global: combina 'up_contrib' + todos os filhos
        ans[u] = finalize(merge(up_contrib, pref[deg]), u);

        // Para cada filho v_i, o estado de 'u' SEM v_i usa up_contrib + pref[i] + suf[i + 1]
        for (int i = 0; i < deg; i++) {
            auto [v, w] = children[i];
            Value without_v = merge(up_contrib, merge(pref[i], suf[i + 1]));
            Value dp_u_without_v = finalize(without_v, u);
            self(self, v, u, lift(dp_u_without_v, v, u, w));
        }
    };

    if (n == 0) return ans;
    dfs_down(dfs_down, root, -1);
    dfs_up(dfs_up, root, -1, identity());
    return ans;
}

// ============================================================================
// EXEMPLO A (Sem inverso: maior distancia ponderada partindo de cada no)
// ============================================================================
vector<ll> max_dist_each_node(int n, const vector<vector<pair<int, ll>>>& adj, int root = 1) {
    return rerooting_dp<ll, ll>(
        n, adj,
        []() { return 0LL; },                                // identity
        [](ll a, ll b) { return max(a, b); },                // merge
        [](ll dp_v, int, int, ll w) { return dp_v + w; },    // lift
        [](ll agg, int) { return agg; },                     // finalize
        root
    );
}

// ============================================================================
// EXEMPLO B (Direto e curto: soma das distancias de cada no ate todos - CSES)
// ============================================================================
// Quando a operacao TEM inverso (soma), da para fazer direto em 20 linhas:
// ao mover a raiz de u -> v, os sz[v] nos aproximam 1 e os (n - sz[v]) afastam 1.
vector<ll> sum_of_distances_all_roots(int n, const vector<vector<int>>& adj, int root = 1) {
    int V = adj.size();
    vector<ll> sz(V, 0), ans(V, 0);

    auto dfs1 = [&](auto& self, int u, int p, int d) -> void {
        sz[u] = 1;
        ans[root] += d;
        for (int v : adj[u]) {
            if (v == p) continue;
            self(self, v, u, d + 1);
            sz[u] += sz[v];
        }
    };

    auto dfs2 = [&](auto& self, int u, int p) -> void {
        for (int v : adj[u]) {
            if (v == p) continue;
            ans[v] = ans[u] - sz[v] + (n - sz[v]);
            self(self, v, u);
        }
    };

    dfs1(dfs1, root, -1, 0);
    dfs2(dfs2, root, -1);
    return ans;
}
