int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    SegTree st(n);
    st.build(a);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            // Update: altera posição pos (0-indexed) para val
            int pos;
            ll val;
            cin >> pos >> val;
            st.update(pos, val);
        } else {
            // Query: maior subarray no intervalo [l, r)
            int l, r;
            cin >> l >> r;
            // Caso o problema permita subarray vazio (soma 0), use max(0LL, st.query(l, r).ans)
            cout << st.query(l, r).ans << "\n";
        }
    }

    return 0;
}
