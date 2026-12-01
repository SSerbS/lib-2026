#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>

using namespace std;

struct Edge {
    int u, v;
    long long w;
    int id; // opcional: útil para recuperar o índice original da aresta
};

struct DSU {
    vector<int> parent, sz;

    // Utilidade: Inicializa a estrutura de conjuntos disjuntos para vértices 1-indexados.
    // Contrato: Recebe n >= 1; cria n componentes isoladas em O(N) de tempo e espaço.
    DSU(int n) : parent(n + 1), sz(n + 1, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    // Utilidade: Encontra o representante (raiz) da componente de u com compressão de caminho.
    // Contrato: Recebe 1 <= u <= n; retorna a raiz da componente em O(alpha(N)) amortizado.
    int find(int u) {
        return parent[u] == u ? u : parent[u] = find(parent[u]);
    }

    // Utilidade: Une as componentes de u e v usando união por tamanho (union by size).
    // Contrato: Recebe 1 <= u, v <= n; retorna true se uniu componentes distintas (false caso contrário) em O(alpha(N)).
    bool join(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) return false;
        if (sz[u] < sz[v]) swap(u, v);
        parent[v] = u;
        sz[u] += sz[v];
        return true;
    }
};

// Utilidade: Constrói a MST, MaxST ou uma floresta geradora com target_comps componentes via Kruskal.
// Contrato: Recebe n >= 1, arestas (1-indexadas), maximize (false=MST, true=MaxST) e target_comps >= 1; retorna {custo_total, arestas_usadas} em O(M log M).
pair<long long, vector<Edge>> kruskal(int n, vector<Edge> edges, bool maximize = false, int target_comps = 1) {
    sort(edges.begin(), edges.end(), [maximize](const Edge& a, const Edge& b) {
        return maximize ? a.w > b.w : a.w < b.w;
    });

    DSU dsu(n);
    long long total_cost = 0;
    vector<Edge> chosen;
    chosen.reserve(max(0, n - target_comps));
    int comps = n;

    for (const auto& e : edges) {
        if (comps == target_comps) break;
        if (dsu.join(e.u, e.v)) {
            total_cost += e.w;
            chosen.push_back(e);
            comps--;
        }
    }

    return {total_cost, chosen};
}
