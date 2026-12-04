#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct TreeDiameter {
    int length;          // Numero de arestas no diametro
    vector<int> path;    // Caminho completo [A, ..., B] do diametro (length + 1 vertices)
    vector<int> centers; // 1 centro (se length par) ou 2 centros (se length impar)
};

// Diametro + Caminho + Centros da Arvore (Nao-Ponderada) - O(N)
// O centro minimiza max_v dist(c, v) = ceil(length / 2).
// Funciona 1-indexado (passe any_node = 1) ou 0-indexado (passe any_node = 0).
TreeDiameter tree_diameter(const vector<vector<int>>& adj, int any_node = 1) {
    int V = adj.size();

    auto bfs = [&](int src) {
        vector<int> dist(V, -1), parent(V, -1);
        queue<int> q;
        dist[src] = 0;
        q.push(src);
        int far = src;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (dist[u] > dist[far]) far = u;
            for (int v : adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    parent[v] = u;
                    q.push(v);
                }
            }
        }
        return tuple{far, dist, parent};
    };

    auto [A, _, __] = bfs(any_node);
    auto [B, ___, parent] = bfs(A);

    vector<int> path;
    for (int v = B; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());

    int len = (int)path.size() - 1;
    vector<int> centers = {path[len / 2]};
    if (len % 2 == 1) centers.push_back(path[len / 2 + 1]);

    return {len, path, centers};
}

// Diametro Ponderado + Excentricidade de todos os nos - O(N) | Requer pesos w >= 0.
// Retorna {diametro, extremo_A, extremo_B, max_dist}, onde max_dist[u] = maior distancia a partir de u.
tuple<ll, int, int, vector<ll>> weighted_tree_diameter(const vector<vector<pair<int, ll>>>& adj, int any_node = 1) {
    int V = adj.size();

    auto dfs_dist = [&](int src) {
        vector<ll> dist(V, -1);
        int far = src;
        auto dfs = [&](auto& self, int u, int p, ll d) -> void {
            dist[u] = d;
            if (d > dist[far]) far = u;
            for (auto [v, w] : adj[u]) {
                if (v != p) self(self, v, u, d + w);
            }
        };
        dfs(dfs, src, -1, 0);
        return pair{far, dist};
    };

    auto [A, _] = dfs_dist(any_node);
    auto [B, distA] = dfs_dist(A);
    auto [__, distB] = dfs_dist(B);

    vector<ll> max_dist(V, 0);
    for (int i = 0; i < V; i++) {
        if (distA[i] != -1) max_dist[i] = max(distA[i], distB[i]);
    }
    return {distA[B], A, B, max_dist};
}
