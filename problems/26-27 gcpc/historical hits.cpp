#include <bits/stdc++.h>
using namespace std;

static constexpr int MOD = 998244353;

inline void add_mod(int& a, int b) {
    a += b;
    if (a >= MOD) a -= MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, int>> cards(n);
    for (int i = 0; i < n; i++) cin >> cards[i].first >> cards[i].second;
    sort(cards.begin(), cards.end());

    vector<int> a(n + 2), b(n + 2);
    for (int i = 1; i <= n; i++) {
        a[i] = cards[i - 1].first;
        b[i] = cards[i - 1].second;
    }

    vector<int> L(n + 1), R(n + 1);
    for (int k = 1; k <= n; k++) {
        L[k] = (int)(lower_bound(a.begin() + 1, a.begin() + n + 1, b[k]) - a.begin()) - 1;
        R[k] = (int)(upper_bound(a.begin() + 1, a.begin() + n + 1, b[k]) - a.begin());
    }

    int N = n + 2;
    vector<int> inv(n + 1, 1);
    for (int i = 2; i <= n; i++) {
        inv[i] = (int)(1LL * (MOD - MOD / i) * inv[MOD % i] % MOD);
    }

    // 2D difference array for cnt[l][r]
    vector<vector<int>> cnt(N + 1, vector<int>(N + 1, 0));
    for (int k = 1; k <= n; k++) {
        int max_l = min(k - 1, L[k]);
        int min_r = max(k + 1, R[k]);
        if (max_l >= 0 && min_r <= n + 1) {
            cnt[0][min_r]++;
            cnt[max_l + 1][min_r]--;
        }
    }
    for (int l = 0; l < N; l++) {
        for (int r = 0; r < N; r++) {
            if (l > 0) cnt[l][r] += cnt[l - 1][r];
            if (r > 0) cnt[l][r] += cnt[l][r - 1];
            if (l > 0 && r > 0) cnt[l][r] -= cnt[l - 1][r - 1];
        }
    }

    vector<vector<int>> addL(N, vector<int>(N, 0));
    vector<vector<int>> addR(N, vector<int>(N, 0));
    vector<int> curL(N, 0), curR(N, 0);

    int ans = 0;
    for (int len = 1; len <= n + 1; len++) {
        for (int l = 0; l + len <= n + 1; l++) {
            int r = l + len;
            add_mod(curL[l], addL[l][r]);
            add_mod(curR[r], addR[r][l]);

            int c = cnt[l][r];
            int val = 0;
            if (c > 0) {
                int s = curL[l];
                add_mod(s, curR[r]);
                val = (int)((1 + 1LL * s * inv[c]) % MOD);
            }
            if (l == 0 && r == n + 1) ans = val;

            if (val > 0) {
                if (r >= 1 && r <= n && l <= L[r]) {
                    int posR = max(r + 1, R[r]);
                    if (posR <= n + 1) add_mod(addL[l][posR], val);
                }
                if (l >= 1 && l <= n && r >= R[l]) {
                    int posL = min(l - 1, L[l]);
                    if (posL >= 0) add_mod(addR[r][posL], val);
                }
            }
        }
    }

    cout << ans << "\n";
    return 0;
}
