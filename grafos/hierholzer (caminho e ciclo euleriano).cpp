#include <bits/stdc++.h>
using namespace std;

struct EulerWalk {
    vector<int> verts;    // Sequencia de M + 1 vertices do passeio ({} se impossivel)
    vector<int> edge_ids; // Sequencia dos M indices das arestas usadas na ordem do passeio
};

// Hierholzer Iterativo - O(N + M) | Caminho ou Circuito Euleriano (Direcionado e Nao-Direcionado).
// Suporta multiarestas, self-loops e vertices 0-indexados [0..n-1] ou 1-indexados [1..n].
// Parametros:
// - directed: true para grafo direcionado, false para nao-direcionado.
// - require_circuit: true se exigir ciclo fechado (inicio == fim); false aceita trilha aberta.
// - forced_start: passe o vertice inicial se o problema fixar a origem (ou -1 para livre escolha).
EulerWalk euler_walk(int n, const vector<pair<int, int>>& edges, bool directed,
                     bool require_circuit = false, int forced_start = -1) {
    int m = edges.size();
    if (m == 0) {
        int s = (forced_start != -1 ? forced_start : 1);
        return {{s}, {}};
    }

    int V = n + 1;
    vector<vector<pair<int, int>>> adj(V);
    vector<int> in(V, 0), out(V, 0);

    for (int id = 0; id < m; id++) {
        auto [u, v] = edges[id];
        adj[u].emplace_back(v, id);
        out[u]++;
        in[v]++;
        if (!directed) adj[v].emplace_back(u, id);
    }

    int start = forced_start;

    if (directed) {
        int start_cand = -1, cnt_start = 0, cnt_end = 0;
        for (int i = 0; i < V; i++) {
            if (out[i] - in[i] == 1) {
                cnt_start++;
                start_cand = i;
            } else if (in[i] - out[i] == 1) {
                cnt_end++;
            } else if (in[i] != out[i]) {
                return {};
            }
        }
        if (require_circuit && (cnt_start != 0 || cnt_end != 0)) return {};
        if (!(cnt_start == 0 && cnt_end == 0) && !(cnt_start == 1 && cnt_end == 1)) return {};

        if (cnt_start == 1) {
            if (forced_start != -1 && forced_start != start_cand) return {};
            start = start_cand;
        } else if (start == -1) {
            for (int i = 0; i < V; i++) {
                if (out[i] > 0) { start = i; break; }
            }
        }
    } else {
        vector<int> odd;
        for (int i = 0; i < V; i++) {
            if (adj[i].size() % 2 == 1) odd.push_back(i);
        }
        if (require_circuit && !odd.empty()) return {};
        if (!odd.empty() && odd.size() != 2) return {};

        if (odd.size() == 2) {
            if (forced_start != -1 && forced_start != odd[0] && forced_start != odd[1]) return {};
            start = (forced_start != -1 ? forced_start : odd[0]);
        } else if (start == -1) {
            for (int i = 0; i < V; i++) {
                if (!adj[i].empty()) { start = i; break; }
            }
        }
    }

    if (start == -1) return {};

    vector<int> it(V, 0), verts, edge_ids;
    vector<char> used(m, 0);
    vector<pair<int, int>> st = {{start, -1}};

    while (!st.empty()) {
        int u = st.back().first;
        while (it[u] < (int)adj[u].size() && used[adj[u][it[u]].second]) {
            it[u]++;
        }
        if (it[u] == (int)adj[u].size()) {
            verts.push_back(u);
            if (st.back().second != -1) edge_ids.push_back(st.back().second);
            st.pop_back();
        } else {
            auto [v, id] = adj[u][it[u]++];
            used[id] = 1;
            st.emplace_back(v, id);
        }
    }

    // Se sobrou alguma aresta em outra componente desconexa, nao existe passeio euleriano
    if ((int)verts.size() != m + 1) return {};

    reverse(verts.begin(), verts.end());
    reverse(edge_ids.begin(), edge_ids.end());
    return {verts, edge_ids};
}
