#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// ============================================================================
// 1. LAZY SEGMENT TREE GENERICA + SEGTREE WALK - O(log N)
// ============================================================================
// Intervalos semi-abertos [l, r) em [0, n), identico a SegTree padrao da lib.
// O que implementar em Node e Tag:
// - Node():                elemento neutro da query.
// - Node(val):             construtor de uma folha unitaria.
// - Node::merge(l, r):     combina filho esquerdo e filho direito.
// - node.apply(tag, len):  atualiza os valores de 'node' (de tamanho 'len') com 'tag'.
// - Tag():                 tag identidade (has_op() == false).
// - tag.compose(new_tag):  acumula 'new_tag' sobre a 'tag' pendente do filho.
template <typename Node, typename Tag>
struct LazySegTree {
    int n;
    vector<Node> t;
    vector<Tag> lz;

    LazySegTree(int n) : n(n), t(4 * max(1, n)), lz(4 * max(1, n)) {
        if (n > 0) build_empty(1, 0, n);
    }

    template <typename T>
    LazySegTree(const vector<T>& a)
        : n(a.size()), t(4 * max(1, (int)a.size())), lz(4 * max(1, (int)a.size())) {
        if (n > 0) build(a, 1, 0, n);
    }

    void build_empty(int v, int tl, int tr) {
        if (tr - tl == 1) {
            t[v] = Node(0);
            return;
        }
        int tm = tl + (tr - tl) / 2;
        build_empty(v * 2, tl, tm);
        build_empty(v * 2 + 1, tm, tr);
        t[v] = Node::merge(t[v * 2], t[v * 2 + 1]);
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

    void apply_node(int v, int len, const Tag& tag) {
        t[v].apply(tag, len);
        lz[v].compose(tag);
    }

    void push(int v, int tl, int tr) {
        if (!lz[v].has_op()) return;
        int tm = tl + (tr - tl) / 2;
        apply_node(v * 2, tm - tl, lz[v]);
        apply_node(v * 2 + 1, tr - tm, lz[v]);
        lz[v] = Tag();
    }

    void range_apply(int v, int tl, int tr, int l, int r, const Tag& tag) {
        if (r <= tl || tr <= l) return;
        if (l <= tl && tr <= r) {
            apply_node(v, tr - tl, tag);
            return;
        }
        push(v, tl, tr);
        int tm = tl + (tr - tl) / 2;
        range_apply(v * 2, tl, tm, l, r, tag);
        range_apply(v * 2 + 1, tm, tr, l, r, tag);
        t[v] = Node::merge(t[v * 2], t[v * 2 + 1]);
    }

    template <typename T>
    void point_set(int v, int tl, int tr, int pos, const T& val) {
        if (tr - tl == 1) {
            t[v] = Node(val);
            lz[v] = Tag();
            return;
        }
        push(v, tl, tr);
        int tm = tl + (tr - tl) / 2;
        if (pos < tm) point_set(v * 2, tl, tm, pos, val);
        else point_set(v * 2 + 1, tm, tr, pos, val);
        t[v] = Node::merge(t[v * 2], t[v * 2 + 1]);
    }

    Node query(int v, int tl, int tr, int l, int r) {
        if (r <= tl || tr <= l) return Node();
        if (l <= tl && tr <= r) return t[v];
        push(v, tl, tr);
        int tm = tl + (tr - tl) / 2;
        return Node::merge(
            query(v * 2, tl, tm, l, r),
            query(v * 2 + 1, tm, tr, l, r)
        );
    }

    template <class Pred>
    int find_first(int v, int tl, int tr, int l, int r, Node& acc, Pred& pred) {
        if (r <= tl || tr <= l) return -1;
        if (l <= tl && tr <= r) {
            Node nxt = Node::merge(acc, t[v]);
            if (!pred(nxt)) {
                acc = nxt;
                return -1;
            }
            if (tr - tl == 1) return tl;
        }
        push(v, tl, tr);
        int tm = tl + (tr - tl) / 2;
        int res = find_first(v * 2, tl, tm, l, r, acc, pred);
        if (res != -1) return res;
        return find_first(v * 2 + 1, tm, tr, l, r, acc, pred);
    }

    template <class Pred>
    int find_last(int v, int tl, int tr, int l, int r, Node& acc, Pred& pred) {
        if (r <= tl || tr <= l) return -1;
        if (l <= tl && tr <= r) {
            Node nxt = Node::merge(t[v], acc);
            if (!pred(nxt)) {
                acc = nxt;
                return -1;
            }
            if (tr - tl == 1) return tl;
        }
        push(v, tl, tr);
        int tm = tl + (tr - tl) / 2;
        int res = find_last(v * 2 + 1, tm, tr, l, r, acc, pred);
        if (res != -1) return res;
        return find_last(v * 2, tl, tm, l, r, acc, pred);
    }

    // Interfaces publicas para intervalo semi-aberto [l, r)
    void range_apply(int l, int r, const Tag& tag) {
        if (l < r) range_apply(1, 0, n, l, r, tag);
    }

    template <typename T>
    void update(int pos, const T& val) { point_set(1, 0, n, pos, val); }

    Node query(int l, int r) {
        if (l >= r) return Node();
        return query(1, 0, n, l, r);
    }

    // Menor indice i em [l, r) com pred(merge(a[l..i])) == true (-1 se nenhum)
    template <class Pred>
    int find_first(int l, int r, Pred pred) {
        if (l >= r) return -1;
        Node acc{};
        return find_first(1, 0, n, l, r, acc, pred);
    }

    // Maior indice i em [l, r) com pred(merge(a[i..r-1])) == true (-1 se nenhum)
    template <class Pred>
    int find_last(int l, int r, Pred pred) {
        if (l >= r) return -1;
        Node acc{};
        return find_last(1, 0, n, l, r, acc, pred);
    }
};

// ============================================================================
// 2. NO + TAG PRONTOS: RANGE ADD + RANGE SET + SOMA / MIN / MAX
// ============================================================================
// Cobre 95% dos problemas de Lazy SegTree em prova:
// - Somar 'x' em [l, r):    seg.range_apply(l, r, RangeTag::add_val(x));
// - Atribuir 'x' em [l, r): seg.range_apply(l, r, RangeTag::set_val(x));
constexpr ll INF = 4e18;

struct RangeTag {
    bool has_set = false;
    ll set_v = 0;
    ll add_v = 0;

    static RangeTag add_val(ll x) { return {false, 0, x}; }
    static RangeTag set_val(ll x) { return {true, x, 0}; }

    bool has_op() const { return has_set || add_v != 0; }

    void compose(const RangeTag& nw) {
        if (nw.has_set) {
            has_set = true;
            set_v = nw.set_v;
            add_v = nw.add_v;
        } else {
            add_v += nw.add_v;
        }
    }
};

struct RangeNode {
    ll sum = 0;
    ll mn = INF;
    ll mx = -INF;

    RangeNode() = default; // Neutro: sum = 0, mn = +INF, mx = -INF
    RangeNode(ll v) : sum(v), mn(v), mx(v) {}

    void apply(const RangeTag& tag, int len) {
        if (mn == INF && mx == -INF) return; // No neutro vazio nao muda
        if (tag.has_set) {
            sum = tag.set_v * len;
            mn = mx = tag.set_v;
        }
        if (tag.add_v != 0) {
            sum += tag.add_v * len;
            mn += tag.add_v;
            mx += tag.add_v;
        }
    }

    static RangeNode merge(const RangeNode& l, const RangeNode& r) {
        RangeNode res;
        res.sum = l.sum + r.sum;
        res.mn  = min(l.mn, r.mn);
        res.mx  = max(l.mx, r.mx);
        return res;
    }
};
