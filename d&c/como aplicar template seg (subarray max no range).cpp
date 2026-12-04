#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// ==========================================
// 1. Estrutura Generica com SegTree Walk - O(log N)
// ==========================================
template <typename Node>
struct SegTree {
    int n;
    vector<Node> t;

    SegTree(int n) : n(n), t(4 * max(1, n)) {}

    template <typename T>
    SegTree(const vector<T>& a) : n(a.size()), t(4 * max(1, (int)a.size())) {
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
        if (r <= tl || tr <= l) return Node(); // Retorna no neutro seguro
        if (l <= tl && tr <= r) return t[v];

        int tm = tl + (tr - tl) / 2;
        return Node::merge(
            query(v * 2, tl, tm, l, r),
            query(v * 2 + 1, tm, tr, l, r)
        );
    }

    template <class Pred>
    int find_first(int v, int tl, int tr, int l, int r, Node& acc, Pred& pred) const {
        if (r <= tl || tr <= l) return -1;
        if (l <= tl && tr <= r) {
            Node nxt = Node::merge(acc, t[v]);
            if (!pred(nxt)) {
                acc = nxt; // Prefixo ainda falso: absorve o bloco inteiro em O(1)
                return -1;
            }
            if (tr - tl == 1) return tl; // Folha exata onde pred virou true!
        }
        int tm = tl + (tr - tl) / 2;
        int res = find_first(v * 2, tl, tm, l, r, acc, pred);
        if (res != -1) return res;
        return find_first(v * 2 + 1, tm, tr, l, r, acc, pred);
    }

    template <class Pred>
    int find_last(int v, int tl, int tr, int l, int r, Node& acc, Pred& pred) const {
        if (r <= tl || tr <= l) return -1;
        if (l <= tl && tr <= r) {
            Node nxt = Node::merge(t[v], acc);
            if (!pred(nxt)) {
                acc = nxt; // Sufixo ainda falso: absorve o bloco inteiro em O(1)
                return -1;
            }
            if (tr - tl == 1) return tl;
        }
        int tm = tl + (tr - tl) / 2;
        int res = find_last(v * 2 + 1, tm, tr, l, r, acc, pred);
        if (res != -1) return res;
        return find_last(v * 2, tl, tm, l, r, acc, pred);
    }

    // Interfaces publicas para intervalo semi-aberto [l, r)
    template <typename T>
    void update(int pos, const T& val) { update(1, 0, n, pos, val); }

    Node query(int l, int r) const {
        if (l >= r) return Node(); // Protecao extra para intervalo vazio
        return query(1, 0, n, l, r);
    }

    // SegTree Walk (Esquerda -> Direita) em O(log N):
    // Retorna o MENOR indice i em [l, r) tal que pred(merge(a[l..i])) == true (ou -1 se nenhum).
    // Exemplos de pred (deve ser monotonico F..F T..T, com pred(Node()) == false):
    // - Primeiro elemento >= X (Hotel Queries): [&](const auto& nd) { return nd.mx >= X; }
    // - k-esimo 1 / menor i com soma >= K:      [&](const auto& nd) { return nd.sum >= K; }
    template <class Pred>
    int find_first(int l, int r, Pred pred) const {
        if (l >= r) return -1;
        Node acc{};
        return find_first(1, 0, n, l, r, acc, pred);
    }

    // SegTree Walk (Direita -> Esquerda) em O(log N):
    // Retorna o MAIOR indice i em [l, r) tal que pred(merge(a[i..r-1])) == true (ou -1 se nenhum).
    template <class Pred>
    int find_last(int l, int r, Pred pred) const {
        if (l >= r) return -1;
        Node acc{};
        return find_last(1, 0, n, l, r, acc, pred);
    }
};

// ==========================================
// 2. Definicao do No (Adaptavel por problema)
// ==========================================
struct MaxSubarrayNode {
    bool is_neutral = true;
    ll sum = 0, pref = 0, suff = 0, ans = 0; // Inicializacao segura contra lixo

    // Construtor padrao = Elemento Neutro
    MaxSubarrayNode() = default;

    // Construtor de folha (subarray nao-vazio; para aceitar vazio use max(0LL, val))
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

/*
================================================================================
O que garante a seguranca desse formato:
1. Inicializacao na declaracao (= 0 e = true): Ao usar MaxSubarrayNode() = default;,
   qualquer no neutro criado tera todos os campos zerados — nunca lixo de memoria.
2. Nao esquecer res.is_neutral = false; no merge: Como res nasce com is_neutral = true
   por padrao, essa linha e a unica coisa que voce precisa lembrar ao escrever o merge.
3. Guarda if (l >= r) na query/walk publica: Evita percorrer a arvore inutilmente
   quando o codigo cliente gera um intervalo vazio.
================================================================================
*/
