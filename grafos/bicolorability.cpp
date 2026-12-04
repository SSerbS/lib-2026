#include <bits/stdc++.h>
using namespace std;

// Bicoloracao / Checagem de Grafo Bipartido - O(N + M)
// Funciona 0-indexado ou 1-indexado e trata grafos desconexos e self-loops.
// Retorna {eh_bipartido, color}, onde color[u] e 0 ou 1 (vazio se nao for bipartido).
pair<bool, vector<int>> check_bipartite(const vector<vector<int>>& adj) {
    int n = adj.size();
    vector<int> color(n, -1);

    for (int i = 0; i < n; i++) {
        if (color[i] != -1) continue;
        queue<int> q;
        color[i] = 0;
        q.push(i);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    q.push(v);
                } else if (color[v] == color[u]) {
                    return {false, {}};
                }
            }
        }
    }
    return {true, color};
}
