#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = 2e18;

struct Edge {
    int u, v;
    ll w;
};

// Bellman-Ford (Single-Source) - O(N * M)
// Suporta pesos negativos e funciona 0-indexado [0..n-1] ou 1-indexado [1..n].
// Retorna {dist, has_neg_cycle}. Todo vertice alcancavel por ciclo negativo a partir de src fica com dist[v] = -INF.
pair<vector<ll>, bool> bellman_ford(int n, int src, const vector<Edge>& edges) {
    vector<ll> dist(n + 1, INF);
    dist[src] = 0;

    for (int rep = 0; rep < n - 1; rep++) {
        bool updated = false;
        for (const auto& [u, v, w] : edges) {
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = max(-INF, dist[u] + w);
                updated = true;
            }
        }
        if (!updated) return {dist, false};
    }

    // Detecta e propaga -INF para todos os vertices afetados por ciclos negativos alcancaveis de src
    bool neg_cycle = false;
    for (int rep = 0; rep < n; rep++) {
        bool updated = false;
        for (const auto& [u, v, w] : edges) {
            if (dist[u] == INF) continue;
            if (dist[u] == -INF || dist[u] + w < dist[v]) {
                if (dist[v] != -INF) {
                    dist[v] = -INF;
                    updated = true;
                }
                neg_cycle = true;
            }
        }
        if (!updated) break;
    }

    return {dist, neg_cycle};
}

// Acha e reconstroi QUALQUER ciclo negativo no grafo direcionado (mesmo desconexo) - O(N * M).
// Retorna o ciclo fechado [x, ..., x] na direcao das arestas, ou {} se nao houver ciclo negativo.
vector<int> find_negative_cycle(int n, const vector<Edge>& edges) {
    vector<ll> dist(n + 1, 0);
    vector<int> parent(n + 1, -1);
    int x = -1;

    for (int rep = 0; rep < n; rep++) {
        x = -1;
        for (const auto& [u, v, w] : edges) {
            if (dist[u] + w < dist[v]) {
                dist[v] = max(-INF, dist[u] + w);
                parent[v] = u;
                x = v;
            }
        }
        if (x == -1) return {};
    }

    // Sobe n vezes para garantir que x esta dentro do ciclo negativo
    for (int i = 0; i < n; i++) x = parent[x];

    vector<int> cycle;
    for (int cur = x;; cur = parent[cur]) {
        cycle.push_back(cur);
        if (cur == x && cycle.size() > 1) break;
    }
    reverse(cycle.begin(), cycle.end());
    return cycle;
}
