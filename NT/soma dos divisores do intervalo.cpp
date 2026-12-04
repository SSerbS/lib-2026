#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using u128 = __uint128_t;

// 1. Crivo de soma dos divisores sigma(x) para todo x em [1, n] - O(N log N)
vector<ll> divisor_sum_sieve(int n) {
    vector<ll> sum_div(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        for (int j = i; j <= n; j += i) {
            sum_div[j] += i;
        }
    }
    return sum_div;
}

// 2. Soma de sigma(x) em [1, n] % mod para N gigante (ate 10^18, CSES Sum of Divisors) - O(sqrt(n))
// Usa: sum_{x=1..n} sigma(x) = sum_{d=1..n} d * floor(n / d), agrupando blocos com mesmo floor(n / d).
ll sum_of_divisors_upto(ll n, ll mod = 1e9 + 7) {
    ll ans = 0;
    for (ll l = 1, r; l <= n; l = r + 1) {
        ll q = n / l;
        r = n / q;
        // Soma da PA (l + ... + r) = (l + r) * (r - l + 1) / 2 exata em u128 (dispensa inv(2)!)
        u128 sum_d = ((u128)(l + r) * (r - l + 1) / 2) % mod;
        ans = (ans + (ll)(sum_d * (q % mod) % mod)) % mod;
    }
    return ans;
}

// Soma de sigma(x) no intervalo [L, R] % mod em O(sqrt(R))
ll sum_of_divisors_range(ll L, ll R, ll mod = 1e9 + 7) {
    if (L > R) return 0;
    ll ans = sum_of_divisors_upto(R, mod) - (L > 1 ? sum_of_divisors_upto(L - 1, mod) : 0);
    return (ans % mod + mod) % mod;
}
