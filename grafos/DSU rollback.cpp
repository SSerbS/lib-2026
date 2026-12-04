// Utilidade: Mantém componentes conexos permitindo desfazer uniões em ordem LIFO (sem path compression).
// Assinatura: DSU_Rollback(int n) -> 0-indexed [0, n-1]; find/unite O(log n), snapshot O(1), rollback O(k).
struct DSU_Rollback {
    vector<int> p, sz;
    vector<pair<int, int>> history; // {filho, pai}
    int comps;

    DSU_Rollback(int n) : p(n), sz(n, 1), comps(n) {
        iota(p.begin(), p.end(), 0);
    }

    int find(int x) const {
        while (p[x] != x) x = p[x];
        return x;
    }

    int snapshot() const {
        return (int)history.size();
    }

    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        history.push_back({b, a});
        p[b] = a;
        sz[a] += sz[b];
        comps--;
        return true;
    }

    // Utilidade: Restaura o estado do DSU exatamente para um ponto salvo anteriormente por snapshot().
    // Assinatura: void rollback(int snap) -> snap <= history.size(); desfaz todas as uniões feitas após snap em O(1) cada.
    void rollback(int snap) {
        while ((int)history.size() > snap) {
            auto [b, a] = history.back();
            history.pop_back();
            p[b] = b;
            sz[a] -= sz[b];
            comps++;
        }
    }

    bool same(int a, int b) const {
        return find(a) == find(b);
    }
};
