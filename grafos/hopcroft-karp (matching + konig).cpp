#include <bits/stdc++.h>
using namespace std;

// Hopcroft-Karp - O(E * sqrt(V)) | Matching Bipartido Maximo + Teorema de Konig.
// Vertices 1-indexados: esquerda em [1..nL] e direita em [1..nR] (0 = sem par).
//
// Relacoes uteis em grafos bipartidos (se M = max_matching() e V = nL + nR):
// - |Min Vertex Cover|     = M
// - |Max Independent Set|  = V - M  (complemento exato do Min Vertex Cover)
// - |Min Edge Cover|       = V - M  (se nao houver vertices isolados)
struct HopcroftKarp {
    int nL, nR;
    vector<vector<int>> adj;
    vector<int> matchL, matchR, dist;

    HopcroftKarp(int nL, int nR)
        : nL(nL), nR(nR), adj(nL + 1), matchL(nL + 1, 0), matchR(nR + 1, 0), dist(nL + 1) {}

    void add_edge(int u, int v) { // 1 <= u <= nL, 1 <= v <= nR
        adj[u].push_back(v);
    }

    bool bfs() {
        queue<int> q;
        bool found_aug = false;
        for (int u = 1; u <= nL; u++) {
            if (matchL[u] == 0) {
                dist[u] = 0;
                q.push(u);
            } else {
                dist[u] = -1;
            }
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                int u2 = matchR[v];
                if (u2 == 0) {
                    found_aug = true;
                } else if (dist[u2] == -1) {
                    dist[u2] = dist[u] + 1;
                    q.push(u2);
                }
            }
        }
        return found_aug;
    }

    bool dfs(int u) {
        for (int v : adj[u]) {
            int u2 = matchR[v];
            if (u2 == 0 || (dist[u2] == dist[u] + 1 && dfs(u2))) {
                matchL[u] = v;
                matchR[v] = u;
                return true;
            }
        }
        dist[u] = -1; // Poda: evita revisitar 'u' sem caminho aumentante nesta fase
        return false;
    }

    int max_matching() {
        int matching = 0;
        while (bfs()) {
            for (int u = 1; u <= nL; u++) {
                if (matchL[u] == 0 && dfs(u)) matching++;
            }
        }
        return matching;
    }

    // Retorna os pares {u, v} escolhidos no matching (chamar apos max_matching()).
    vector<pair<int, int>> get_edges() const {
        vector<pair<int, int>> res;
        for (int u = 1; u <= nL; u++) {
            if (matchL[u] != 0) res.emplace_back(u, matchL[u]);
        }
        return res;
    }

    // Teorema de Konig: retorna {coverL, coverR} do Min Vertex Cover (chamar apos max_matching()).
    // Dica: o Max Independent Set e o complemento: (u nao esta em coverL) e (v nao esta em coverR).
    pair<vector<int>, vector<int>> min_vertex_cover() const {
        vector<char> visL(nL + 1, 0), visR(nR + 1, 0);
        queue<int> q;
        for (int u = 1; u <= nL; u++) {
            if (matchL[u] == 0) {
                visL[u] = 1;
                q.push(u);
            }
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (v == matchL[u] || visR[v]) continue; // Aresta fora do matching (L -> R)
                visR[v] = 1;
                int u2 = matchR[v];                      // Aresta do matching (R -> L)
                if (u2 != 0 && !visL[u2]) {
                    visL[u2] = 1;
                    q.push(u2);
                }
            }
        }

        vector<int> coverL, coverR;
        for (int u = 1; u <= nL; u++) if (!visL[u]) coverL.push_back(u);
        for (int v = 1; v <= nR; v++) if (visR[v]) coverR.push_back(v);
        return {coverL, coverR};
    }
};
