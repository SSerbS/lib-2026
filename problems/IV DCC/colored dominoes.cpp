#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n), b(n), c(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];
    for (int i = 0; i < n; i++) cin >> c[i];

    vector<int> bucket(2 * n + 1, -1);
    for (int i = 0; i < n; i++) {
        bucket[min(a[i], b[i])] = i;
    }

    vector<int> pi(n);
    int pos = 0, last_max = 0;
    for (int v = 1; v <= 2 * n; v++) {
        int idx = bucket[v];
        if (idx == -1) continue;
        int mx = max(a[idx], b[idx]);
        if (mx <= last_max) {
            cout << -1 << '\n';
            return;
        }
        last_max = mx;
        pi[idx] = pos++;
    }

    vector<char> vis(n, 0);
    vector<int> freq(n + 1, 0), touched;
    int ans = 0;
    for (int i = 0; i < n; i++) {
        if (vis[i]) continue;
        int cur = i, len = 0, best = 0;
        while (!vis[cur]) {
            vis[cur] = 1;
            int col = c[cur];
            if (freq[col] == 0) touched.push_back(col);
            best = max(best, ++freq[col]);
            len++;
            cur = pi[cur];
        }
        ans += len - best;
        for (int col : touched) freq[col] = 0;
        touched.clear();
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
