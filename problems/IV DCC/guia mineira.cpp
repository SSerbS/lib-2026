#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, w, k;
    cin >> n >> m >> w >> k;
    vector<int> pos_of(n + 1);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        pos_of[x] = i;
    }
    vector<int> p(m), vals(m);
    for (int i = 0; i < m; i++) {
        int x;
        cin >> x;
        p[i] = vals[i] = pos_of[x];
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int U = vals.size();
    vector<int> comp(m);
    for (int i = 0; i < m; i++) {
        comp[i] = (int)(lower_bound(vals.begin(), vals.end(), p[i]) - vals.begin()) + 1;
    }

    const int INF = 1e9;
    vector<int> dp(m, 0), ndp(m), bit(U + 1);
    int ans = 1;

    for (int len = 2; len <= m; len++) {
        fill(bit.begin(), bit.end(), INF);
        int min_dp = INF, min_wrap = INF;
        bool ok = false;

        for (int j = 0; j < m; j++) {
            int res = INF;
            if (min_dp < INF) res = min(res, min_dp + k);
            if (min_wrap < INF) res = min(res, min_wrap + p[j] + n);

            int q = INF;
            for (int x = comp[j]; x > 0; x -= x & -x) q = min(q, bit[x]);
            if (q < INF) res = min(res, q + p[j]);

            if (res <= w) {
                ndp[j] = res;
                ok = true;
            } else {
                ndp[j] = INF;
            }

            if (dp[j] <= w) {
                min_dp = min(min_dp, dp[j]);
                int val = dp[j] - p[j];
                min_wrap = min(min_wrap, val);
                for (int x = comp[j]; x <= U; x += x & -x) bit[x] = min(bit[x], val);
            }
        }
        if (!ok) break;
        ans = len;
        dp.swap(ndp);
    }
    cout << ans << '\n';
}
