#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Exponenciacao rapida inteira (sem modulo) - O(log exp)
// 'if (exp > 1)' evita overflow desnecessario em base *= base na ultima iteracao.
ll fastexp(ll base, ll exp) {
    ll ans = 1;
    while (exp > 0) {
        if (exp & 1) ans *= base;
        if (exp > 1) base *= base;
        exp >>= 1;
    }
    return ans;
}

// Exponenciacao rapida modular (para mod <= 3 * 10^9) - O(log exp)
ll fpow_mod(ll base, ll exp, ll mod) {
    if (mod == 1) return 0;
    base = (base % mod + mod) % mod;
    ll ans = 1;
    while (exp > 0) {
        if (exp & 1) ans = (ans * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return ans;
}

// Exponenciacao rapida modular de 64 bits (segura p/ mod ate 9 * 10^18 via __int128) - O(log exp)
ll fpow_mod64(ll base, ll exp, ll mod) {
    if (mod == 1) return 0;
    base = (base % mod + mod) % mod;
    ll ans = 1;
    while (exp > 0) {
        if (exp & 1) ans = (ll)((__int128)ans * base % mod);
        base = (ll)((__int128)base * base % mod);
        exp >>= 1;
    }
    return ans;
}
