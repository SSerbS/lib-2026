struct MaxSubarrayNode {
    ll sum, pref, suf, ans;

    // Elemento neutro (permite subarray vazio com soma 0)
    MaxSubarrayNode() : sum(0), pref(0), suf(0), ans(0) {}

    // Folha a partir de um único valor
    MaxSubarrayNode(ll val) {
        sum = val;
        pref = suf = ans = max(0LL, val);
    }

    static MaxSubarrayNode merge(const MaxSubarrayNode& a, const MaxSubarrayNode& b) {
        MaxSubarrayNode res;
        res.sum = a.sum + b.sum;
        res.pref = max(a.pref, a.sum + b.pref);
        res.suf = max(b.suf, b.sum + a.suf);
        res.ans = max({a.ans, b.ans, a.suf + b.pref});
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<ll> a = {5, -4, 4, 3, -5};
    SegTree<MaxSubarrayNode> seg(a);

    // Consulta no intervalo todo [0, 5) -> subarray [5, -4, 4, 3] = 8
    cout << seg.query(0, 5).ans << "\n";

    // Atualiza índice 1 (era -4) para 2 -> array vira {5, 2, 4, 3, -5}
    seg.update(1, 2);

    // Consulta no intervalo [0, 4) -> subarray [5, 2, 4, 3] = 14
    cout << seg.query(0, 4).ans << "\n";

    return 0;
}
