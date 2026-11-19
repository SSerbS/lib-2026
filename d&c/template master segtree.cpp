#include <bits/stdc++.h>
using namespace std;

using ll = long long;

template <typename Node>
struct SegTree {
    int n;
    vector<Node> t;

    SegTree(int n) : n(n), t(4 * n) {}

    SegTree(const vector<ll>& a) : n(a.size()), t(4 * n) {
        build(a, 1, 0, n);
    }

    void build(const vector<ll>& a, int v, int tl, int tr) {
        if (tr - tl == 1) {
            t[v] = Node(a[tl]);
            return;
        }
        int tm = tl + (tr - tl) / 2;
        build(a, v * 2, tl, tm);
        build(a, v * 2 + 1, tm, tr);
        t[v] = Node::merge(t[v * 2], t[v * 2 + 1]);
    }

    Node query(int v, int tl, int tr, int l, int r) {
        if (r <= tl || tr <= l) return Node(); // Elemento neutro
        if (l <= tl && tr <= r) return t[v];

        int tm = tl + (tr - tl) / 2;
        return Node::merge(
            query(v * 2, tl, tm, l, r),
            query(v * 2 + 1, tm, tr, l, r)
        );
    }

    void update(int v, int tl, int tr, int pos, ll new_val) {
        if (tr - tl == 1) {
            t[v] = Node(new_val);
            return;
        }
        int tm = tl + (tr - tl) / 2;
        if (pos < tm) update(v * 2, tl, tm, pos, new_val);
        else update(v * 2 + 1, tm, tr, pos, new_val);

        t[v] = Node::merge(t[v * 2], t[v * 2 + 1]);
    }

    // Interfaces públicas (evitam passar 1, 0, n toda hora)
    Node query(int l, int r) { return query(1, 0, n, l, r); } // [l, r)
    void update(int pos, ll new_val) { update(1, 0, n, pos, new_val); }
};
