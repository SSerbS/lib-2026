#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = 1e18;

// Floyd-Warshall - O(N^3) | Caminho minimo entre todos os pares (1-indexado [1..n]).
// Suporta pesos negativos e multiarestas. Pares afetados por ciclo negativo ficam com -INF.
vector<vector<ll>> floyd_warshall(int n, const vector<tuple<int, int, ll>>& edges, bool directed = false) {
    vector<vector<ll>> d(n + 1, vector<ll>(n + 1, INF));
    for (int i = 1; i <= n; i++) d[i][i] = 0;

    for (auto [u, v, w] : edges) {
        d[u][v] = min(d[u][v], w); // min() evita WA com multiarestas e self-loops
        if (!directed) d[v][u] = min(d[v][u], w);
    }

    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            if (d[i][k] == INF) continue;
            for (int j = 1; j <= n; j++) {
                if (d[k][j] < INF)
                    d[i][j] = min(d[i][j], max(-INF, d[i][k] + d[k][j]));
            }
        }
    }

    // Propaga -INF para todos os pares (i, j) que alcancam e passam por algum ciclo negativo
    for (int k = 1; k <= n; k++) {
        if (d[k][k] < 0) {
            for (int i = 1; i <= n; i++) {
                if (d[i][k] == INF) continue;
                for (int j = 1; j <= n; j++) {
                    if (d[k][j] < INF) d[i][j] = -INF;
                }
            }
        }
    }

    return d;
}
