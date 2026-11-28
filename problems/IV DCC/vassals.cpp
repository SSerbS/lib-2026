#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, v;
    cin >> n >> v;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> par(n + 1, 0), order;
    order.reserve(n);
    order.push_back(1);
    par[1] = -1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int nxt : adj[u]) {
            if (nxt == par[u]) continue;
            par[nxt] = u;
            order.push_back(nxt);
        }
    }

    vector<char> matched(n + 1, 0), cut_up(n + 1, 0);
    int cuts = 0;
    for (int i = n - 1; i >= 1 && cuts < v - 1; i--) {
        int u = order[i], p = par[u];
        if (!matched[u] && !matched[p]) {
            matched[u] = matched[p] = 1;
            cut_up[u] = 1;
            cuts++;
        }
    }

    if (cuts < v - 1) {
        cout << "NAO\n";
        return;
    }

    vector<int> col(n + 1, 0);
    int next_col = 1;
    col[1] = next_col++;
    for (int i = 1; i < n; i++) {
        int u = order[i];
        col[u] = cut_up[u] ? next_col++ : col[par[u]];
    }

    cout << "SIM\n";
    for (int i = 1; i <= n; i++) {
        cout << col[i] << (i == n ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
