#include <bits/stdc++.h>
using namespace std;

// Ordenacao Topologica (Kahn) - O(N + M)
// Grafo 1-indexado [1..n] (adj de tamanho >= n + 1).
// Retorna vetor vazio {} se houver ciclo (nao for DAG).
// Dica: para menor ordem lexicografica, troque queue por priority_queue<int, vector<int>, greater<int>>.
vector<int> toposort(int n, const vector<vector<int>>& adj) {
    vector<int> deg(n + 1, 0);
    for (int u = 1; u <= n; u++) {
        for (int v : adj[u]) deg[v]++;
    }

    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (deg[i] == 0) q.push(i);
    }

    vector<int> ord;
    ord.reserve(n);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        ord.push_back(u);
        for (int v : adj[u]) {
            if (--deg[v] == 0) q.push(v);
        }
    }

    if ((int)ord.size() < n) return {}; // Ciclo detectado
    return ord;
}
