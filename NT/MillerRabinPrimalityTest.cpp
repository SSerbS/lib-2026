#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using u64 = uint64_t;
using u128 = __uint128_t;

// Teste de Primalidade Miller-Rabin Deterministico para 64 bits (n < 2^64)
// Complexidade: O(7 * log(n)) por consulta (7 bases de Sinclair cobrem todo uint64_t).
u64 mul_mod(u64 a, u64 b, u64 mod) {
    return (u64)((u128)a * b % mod);
}

u64 fpow_u64(u64 a, u64 d, u64 mod) {
    u64 res = 1;
    a %= mod;
    while (d > 0) {
        if (d & 1) res = mul_mod(res, a, mod);
        a = mul_mod(a, a, mod);
        d >>= 1;
    }
    return res;
}

bool is_prime_mr(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n == p) return true;
        if (n % p == 0) return false;
    }

    int s = __builtin_ctzll(n - 1);
    u64 d = (n - 1) >> s;

    // 7 bases deterministicas exatas para todo inteiro de 64 bits (< 2^64)
    for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        if (a % n == 0) continue;
        u64 x = fpow_u64(a, d, n);
        if (x == 1 || x == n - 1) continue;

        bool composite = true;
        for (int r = 1; r < s; r++) {
            x = mul_mod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}
