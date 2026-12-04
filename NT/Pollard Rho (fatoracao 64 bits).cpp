#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using u64 = uint64_t;
using u128 = __uint128_t;

/*
================================================================================
       POLLARD'S RHO + MILLER-RABIN (FATORACAO E DIVISORES ATE 10^18)
================================================================================
O que faz:
  Fatora qualquer inteiro de 64 bits (ate ~10^18 / < 2^64) em O(N^(1/4)) esperado
  (< 1 ms na pratica), usando a variante de Brent com GCD em blocos de 128 passos.

Para que serve:
- Fatorar numeros entre 10^13 e 10^18 onde O(sqrt(N)) toma TLE.
- Gerar todos os divisores (ate 103.680 divisores p/ N <= 10^18) rapidamente.
- Calcular phi(N), quantidade/soma de divisores ou ordem multiplicativa p/ N <= 10^18.
================================================================================
*/

namespace PollardRho {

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

bool is_prime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n == p) return true;
        if (n % p == 0) return false;
    }
    int s = __builtin_ctzll(n - 1);
    u64 d = (n - 1) >> s;
    for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        if (a % n == 0) continue;
        u64 x = fpow_u64(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = mul_mod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

// Encontra um fator nao-trivial de 'n' composto - O(n^(1/4)) esperado
u64 pollard_brent(u64 n) {
    if (n % 2 == 0) return 2;
    static mt19937_64 rng(1337);
    while (true) {
        u64 c = rng() % (n - 1) + 1;
        auto f = [&](u64 x) { return (mul_mod(x, x, n) + c) % n; };
        u64 x = rng() % n, y = x, d = 1, q = 1, xs = x;

        for (int lim = 1; d == 1; lim <<= 1) {
            y = x;
            for (int i = 0; i < lim; i++) x = f(x);
            for (int k = 0; k < lim && d == 1; k += 128) {
                xs = x;
                int step = min(128, lim - k);
                for (int i = 0; i < step; i++) {
                    x = f(x);
                    q = mul_mod(q, x > y ? x - y : y - x, n);
                }
                d = std::gcd(q, n);
            }
        }
        if (d == n) {
            x = xs;
            do {
                x = f(x);
                d = std::gcd(x > y ? x - y : y - x, n);
            } while (d == 1);
        }
        if (d != n) return d;
    }
}

// Retorna pares {primo, expoente} ordenados de qualquer n em [1, 2^64 - 1]
vector<pair<u64, int>> factorize(u64 n) {
    vector<u64> raw;
    auto rec = [&](auto& self, u64 m) -> void {
        if (m == 1) return;
        if (is_prime(m)) {
            raw.push_back(m);
            return;
        }
        u64 d = pollard_brent(m);
        self(self, d);
        self(self, m / d);
    };
    rec(rec, n);
    sort(raw.begin(), raw.end());

    vector<pair<u64, int>> res;
    for (u64 p : raw) {
        if (res.empty() || res.back().first != p) res.emplace_back(p, 1);
        else res.back().second++;
    }
    return res;
}

// Gera TODOS os divisores ordenados de qualquer n ate 10^18
vector<u64> get_divisors(u64 n) {
    vector<u64> divs = {1};
    for (auto [p, e] : factorize(n)) {
        size_t sz = divs.size();
        u64 pw = 1;
        for (int k = 0; k < e; k++) {
            pw *= p;
            for (size_t i = 0; i < sz; i++) divs.push_back(divs[i] * pw);
        }
    }
    sort(divs.begin(), divs.end());
    return divs;
}

} // namespace PollardRho
