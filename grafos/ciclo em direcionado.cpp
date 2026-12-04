#include <bits/stdc++.h>
using namespace std;

// Ciclo em Grafo Direcionado (3 cores) - O(N + M)
// Funciona 0-indexado ou 1-indexado, desconexo, e suporta self-loops.
// Retorna o ciclo fechado [s, ..., s] na direcao das arestas, ou {} se for DAG.
vector<int> find_cycle_directed(const vector<vector<int>>& adj) {
    int n = adj.size();
    vector<char> state(n, 0); // 0 = nao visitado, 1 = na pilha atual, 2 = finalizado
    vector<int> parent(n, -1);
    int cycle_start = -1, cycle_end = -1;

    auto dfs = [&](auto& self, int u) -> bool {
        state[u] = 1;
        for (int v : adj[u]) {
            if (state[v] == 0) {
                parent[v] = u;
                if (self(self, v)) return true;
            } else if (state[v] == 1) {
                // Aresta de retorno encontrada (u -> v, com v ainda ativo na pilha)
                cycle_start = v;
                cycle_end = u;
                return true;
            }
        }
        state[u] = 2;
        return false;
    };

    for (int i = 0; i < n; i++) {
        if (state[i] == 0 && dfs(dfs, i)) break;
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
