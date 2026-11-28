#include <bits/stdc++.h>
using namespace std;

static constexpr long long MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> sym_mask(n, 0);
    for (int i = 0; i < m; i++) {
        int k;
        cin >> k;
        while (k--) {
            int x;
            cin >> x;
            sym_mask[x - 1] |= (1 << i);
        }
    }

    int N = 1 << m;
    vector<int> cnt(N, 0);
    for (int x = 0; x < n; x++) cnt[sym_mask[x]]++;

    for (int b = 0; b < m; b++) {
        for (int mask = 0; mask < N; mask++) {
            if (mask & (1 << b)) cnt[mask] += cnt[mask ^ (1 << b)];
        }
    }

    vector<long long> fact(n + 1, 1);
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;

    int full = N - 1;
    long long ans = 0;
    for (int S = 0; S < N; S++) {
        int free_syms = cnt[full ^ S];
        if (__builtin_popcount(S) & 1) ans = (ans - fact[free_syms] + MOD) % MOD;
        else ans = (ans + fact[free_syms]) % MOD;
    }
    cout << ans << '\n';
}
