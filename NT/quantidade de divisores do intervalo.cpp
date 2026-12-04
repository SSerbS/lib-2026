#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// 1. Crivo de quantidade de divisores d(x) para todo x em [1, n] - O(N log N)
vector<int> divisor_count_sieve(int n) {
    vector<int> num_div(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        for (int j = i; j <= n; j += i) {
            num_div[j]++;
        }
    }
    return num_div;
}

// 2. Soma de d(x) em [1, n] para N gigante (ate ~10^16) via Harmonic Lemma - O(sqrt(n))
// Usa a identidade: sum_{x=1..n} d(x) = sum_{i=1..n} floor(n / i).
ll sum_divisor_count_upto(ll n) {
    ll ans = 0;
    for (ll l = 1, r; l <= n; l = r + 1) {
        ll q = n / l;
        r = n / q; // Maior 'r' tal que floor(n / r) == q
        ans += q * (r - l + 1);
    }
    return ans;
}

// Soma de d(x) no intervalo [L, R] em O(sqrt(R))
ll sum_divisor_count_range(ll L, ll R) {
    if (L > R) return 0;
    return sum_divisor_count_upto(R) - (L > 1 ? sum_divisor_count_upto(L - 1) : 0);
}
