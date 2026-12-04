#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = 4e18;

// Dijkstra - O((N + M) log M) | Caminho minimo de src para todos (pesos w >= 0).
// adj[u] = lista de {vizinho, peso}. Funciona 0-indexado (tam n) ou 1-indexado (tam n + 1).
pair<vector<ll>, vector<int>> dijkstra(const vector<vector<pair<int, ll>>>& adj, int src) {
    int n = adj.size();
    vector<ll> dist(n, INF);
    vector<int> parent(n, -1);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;

    dist[src] = 0;
    pq.emplace(0, src);

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.emplace(dist[v], v);
            }
        }
    }
    return {dist, parent};
}

// Reconstroi o caminho minimo de src ate dst (retorna {} se inalcancavel).
vector<int> restore_path(int src, int dst, const vector<int>& parent) {
    vector<int> path;
    for (int v = dst; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    if (path.empty() || path[0] != src) return {};
    return path;
}
