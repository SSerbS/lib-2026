#include <bits/stdc++.h>
using namespace std;

// Ciclo em Grafo Nao-Direcionado - O(N + M)
// Funciona 0-indexado ou 1-indexado, desconexo, e suporta multiarestas e self-loops.
// Retorna o ciclo fechado [s, ..., s], ou {} se o grafo for uma floresta (aciclico).
vector<int> find_cycle_undirected(const vector<vector<int>>& adj) {
    int n = adj.size();
    vector<char> vis(n, 0);
    vector<int> parent(n, -1);
    int cycle_start = -1, cycle_end = -1;

    auto dfs = [&](auto& self, int u, int p) -> bool {
        vis[u] = 1;
        bool skipped_parent = false;
        for (int v : adj[u]) {
            // Ignora apenas UMA ocorrencia da aresta que veio do pai (trata multiarestas!)
            if (v == p && !skipped_parent) {
                skipped_parent = true;
                continue;
            }
            if (vis[v]) {
                cycle_start = v;
                cycle_end = u;
                return true;
            }
            parent[v] = u;
            if (self(self, v, u)) return true;
        }
        return false;
    };

    for (int i = 0; i < n; i++) {
        if (!vis[i] && dfs(dfs, i, -1)) break;
    }

    if (cycle_start == -1) return {};

    vector<int> cycle;
    cycle.push_back(cycle_start);
    for (int v = cycle_end; v != cycle_start; v = parent[v]) {
        cycle.push_back(v);
    }
    cycle.push_back(cycle_start); // Remova se quiser apenas os vertices unicos do ciclo
    reverse(cycle.begin(), cycle.end());
    return cycle;
}
