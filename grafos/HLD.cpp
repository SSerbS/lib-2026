#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Heavy-Light Decomposition (HLD) - Build O(N) | Path O(log^2 N) | Subtree/LCA O(log N)
// Compativel direto com o template master segtree.cpp (intervalos semi-abertos [l, r) em [0, n)).
//
// VALUES_ON_EDGES = false -> valores nos VERTICES.
// VALUES_ON_EDGES = true  -> valores nas ARESTAS (guarde o peso da aresta (u, v) em edge_node(u, v)).
// Funciona 1-indexado [1..n] (passe V = n + 1, root = 1) ou 0-indexado [0..n-1] (passe V = n, root = 0).
template <bool VALUES_ON_EDGES = false>
struct HLD {
    int n, timer = 0;
    vector<vector<int>> adj;
    vector<int> par, dep, sz, head, pos, out, ver;

    HLD(int n_nodes, int V_alloc = -1) : n(n_nodes) {
        int V = (V_alloc == -1 ? n_nodes + 1 : V_alloc);
        adj.resize(V);
        par.assign(V, -1);
        dep.assign(V, 0);
        sz.assign(V, 0);
        head.assign(V, 0);
        pos.assign(V, 0);
        out.assign(V, 0);
        ver.assign(n_nodes, 0);
    }

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs_sz(int u, int p) {
        sz[u] = 1;
        par[u] = p;
        for (int& v : adj[u]) {
            if (v == p) continue;
            dep[v] = dep[u] + 1;
            dfs_sz(v, u);
            sz[u] += sz[v];
            if (adj[u][0] == p || sz[v] > sz[adj[u][0]]) {
                swap(v, adj[u][0]); // Filho pesado fica sempre na posicao 0
            }
        }
    }

    void dfs_hld(int u, int p) {
        ver[timer] = u;
        pos[u] = timer++;
        for (int v : adj[u]) {
            if (v == p) continue;
            head[v] = (v == adj[u][0] ? head[u] : v);
            dfs_hld(v, u);
        }
        out[u] = timer;
    }

    void build(int root = 1) {
        timer = 0;
        dep[root] = 0;
        head[root] = root;
        dfs_sz(root, -1);
        dfs_hld(root, -1);
    }

    // Para VALUES_ON_EDGES = true: retorna o vertice mais fundo que representa a aresta (u, v).
    int edge_node(int u, int v) const {
        return dep[u] > dep[v] ? u : v;
    }

    // LCA em O(log N)
    int lca(int u, int v) const {
        while (head[u] != head[v]) {
            if (dep[head[u]] < dep[head[v]]) swap(u, v);
            u = par[head[u]];
        }
        return dep[u] < dep[v] ? u : v;
    }

    // Distancia em numero de arestas em O(log N)
    int dist(int u, int v) const {
        return dep[u] + dep[v] - 2 * dep[lca(u, v)];
    }

    // k-esimo ancestral de 'u' em O(log N) e O(N) de memoria (-1 se nao existir)
    int kth_ancestor(int u, int k) const {
        if (k > dep[u]) return -1;
        while (u != -1) {
            int h = head[u];
            int len = pos[u] - pos[h];
            if (k <= len) return ver[pos[u] - k];
            k -= len + 1;
            u = par[h];
        }
        return -1;
    }

    // Aplica op(l, r) em cada bloco contiguo [l, r) semi-aberto do caminho entre u e v.
    // Requer operacao COMUTATIVA (soma, max, min, xor, gcd) tanto para query quanto para lazy update.
    template <class F>
    void process_path(int u, int v, F&& op) const {
        while (head[u] != head[v]) {
            if (dep[head[u]] < dep[head[v]]) swap(u, v);
            op(pos[head[u]], pos[u] + 1);
            u = par[head[u]];
        }
        if (dep[u] > dep[v]) swap(u, v);
        if (pos[u] + VALUES_ON_EDGES < pos[v] + 1) {
            op(pos[u] + VALUES_ON_EDGES, pos[v] + 1);
        }
    }

    // Wrappers prontos para o SegTree<Node> da lib (d&c/template master segtree.cpp):
    template <class Seg, class Node = decltype(declval<Seg>().query(0, 0))>
    Node query_path(int u, int v, Seg& seg) const {
        Node res{}; // Elemento neutro
        process_path(u, v, [&](int l, int r) {
            res = Node::merge(res, seg.query(l, r));
        });
        return res;
    }

    template <class Seg, class Node = decltype(declval<Seg>().query(0, 0))>
    Node query_subtree(int u, Seg& seg) const {
        if (pos[u] + VALUES_ON_EDGES >= out[u]) return Node{};
        return seg.query(pos[u] + VALUES_ON_EDGES, out[u]);
    }

    template <class Seg>
    void update_point(int u, ll new_val, Seg& seg) const {
        seg.update(pos[u], new_val);
    }
};
