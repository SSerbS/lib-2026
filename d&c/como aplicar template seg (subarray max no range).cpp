#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// ==========================================
// 1. Estrutura Genérica (Intocável)
// ==========================================
template <typename Node>
struct SegTree {
    int n;
    vector<Node> t;

    SegTree(int n) : n(n), t(4 * n) {}

    template <typename T>
    SegTree(const vector<T>& a) : n(a.size()), t(4 * n) {
        if (n > 0) build(a, 1, 0, n);
    }

    template <typename T>
    void build(const vector<T>& a, int v, int tl, int tr) {
        if (tr - tl == 1) {
            t[v] = Node(a[tl]);
            return;
        }
        int tm = tl + (tr - tl) / 2;
        build(a, v * 2, tl, tm);
        build(a, v * 2 + 1, tm, tr);
        t[v] = Node::merge(t[v * 2], t[v * 2 + 1]);
    }

    template <typename T>
    void update(int v, int tl, int tr, int pos, const T& val) {
        if (tr - tl == 1) {
            t[v] = Node(val);
            return;
        }
        int tm = tl + (tr - tl) / 2;
        if (pos < tm) update(v * 2, tl, tm, pos, val);
        else update(v * 2 + 1, tm, tr, pos, val);
        t[v] = Node::merge(t[v * 2], t[v * 2 + 1]);
    }

    Node query(int v, int tl, int tr, int l, int r) const {
        if (r <= tl || tr <= l) return Node(); // Retorna nó neutro seguro
        if (l <= tl && tr <= r) return t[v];

        int tm = tl + (tr - tl) / 2;
        return Node::merge(
            query(v * 2, tl, tm, l, r),
            query(v * 2 + 1, tm, tr, l, r)
        );
    }

    // Interfaces públicas para intervalo semi-aberto [l, r)
    template <typename T>
    void update(int pos, const T& val) { update(1, 0, n, pos, val); }

    Node query(int l, int r) const {
        if (l >= r) return Node(); // Proteção extra para intervalo vazio
        return query(1, 0, n, l, r);
    }
};

// ==========================================
// 2. Definição do Nó (Adaptável por problema)
// ==========================================
struct MaxSubarrayNode {
    bool is_neutral = true;
    ll sum = 0, pref = 0, suff = 0, ans = 0; // Inicialização segura contra lixo

    // Construtor padrão = Elemento Neutro
    MaxSubarrayNode() = default;

    // Construtor de folha (subarray não-vazio; para aceitar vazio use max(0LL, val))
    MaxSubarrayNode(ll val)
        : is_neutral(false), sum(val), pref(val), suff(val), ans(val) {}

    static MaxSubarrayNode merge(const MaxSubarrayNode& l, const MaxSubarrayNode& r) {
        if (l.is_neutral) return r;
        if (r.is_neutral) return l;

        MaxSubarrayNode res;
        res.is_neutral = false;
        res.sum  = l.sum + r.sum;
        res.pref = max(l.pref, l.sum + r.pref);
        res.suff = max(r.suff, r.sum + l.suff);
        res.ans  = max({l.ans, r.ans, l.suff + r.pref});
        return res;
    }
};

// ==========================================
// 3. Uso
// ==========================================
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<ll> a = {-5, -2, -8, -1, -4};
    SegTree<MaxSubarrayNode> seg(a);

    // Subarray não-vazio em [-5, -2, -8, -1, -4] -> -1
    cout << seg.query(0, 5).ans << "\n";

    // Intervalo vazio [3, 3) -> retorna 0 (sem lixo de memória)
    cout << seg.query(3, 3).ans << "\n";

    seg.update(2, 10); // {-5, -2, 10, -1, -4}
    cout << seg.query(1, 4).ans << "\n"; // 10

    return 0;
}

O que garante a segurança desse formato
Inicialização na declaração (= 0 e = true): Ao usar MaxSubarrayNode() = default;, o compilador garante que qualquer nó neutro criado terá todos os campos zerados — nunca lixo de memória.

Não esquecer res.is_neutral = false; no merge: Como res nasce com is_neutral = true por padrão, essa linha é a única coisa que você precisa lembrar ao escrever o merge de um novo Node.

Guarda if (l >= r) na query pública: Evita percorrer a árvore inutilmente quando o código cliente gera um intervalo vazio.
