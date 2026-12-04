#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

// 0-1 BFS - O(N + M) | Caminho minimo quando pesos sao apenas 0 ou 1.
// adj[u] = lista de {vizinho, peso (0 ou 1)}. Funciona 0-indexado ou 1-indexado.
// Retorna {dist, parent}. Vertices inalcancaveis ficam com dist[v] = INF.
pair<vector<int>, vector<int>> bfs_01(const vector<vector<pair<int, int>>>& adj, int src) {
    int n = adj.size();
    vector<int> dist(n, INF), parent(n, -1);
    vector<char> vis(n, 0);
    deque<int> dq;

    dist[src] = 0;
    dq.push_front(src);

    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        if (vis[u]) continue; // Garante que cada vertice expande arestas no maximo 1 vez
        vis[u] = 1;

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                if (w == 0) dq.push_front(v);
                else dq.push_back(v);
            }
        }
    }
    return {dist, parent};
}

struct MSBFS {
    vector<int> dist;   // Menor distancia ate alguma fonte (-1 se inalcancavel)
    vector<int> parent; // Pai na arvore de caminhos minimos
    vector<int> root;   // Qual fonte de 'sources' alcancou o vertice primeiro
};

// Multi-source BFS - O(N + M) | Menor distancia de cada vertice ate o conjunto 'sources'.
// Funciona 0-indexado ou 1-indexado.
MSBFS multi_source_bfs(const vector<vector<int>>& adj, const vector<int>& sources) {
    int n = adj.size();
    MSBFS res{vector<int>(n, -1), vector<int>(n, -1), vector<int>(n, -1)};
    queue<int> q;

    for (int s : sources) {
        if (res.dist[s] == -1) {
            res.dist[s] = 0;
            res.root[s] = s;
            q.push(s);
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (res.dist[v] == -1) {
                res.dist[v] = res.dist[u] + 1;
                res.parent[v] = u;
                res.root[v] = res.root[u];
                q.push(v);
            }
        }
    }
    return res;
}
