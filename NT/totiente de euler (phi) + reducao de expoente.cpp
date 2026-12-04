#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using u128 = __uint128_t;

/*
================================================================================
       TOTIENTE DE EULER (PHI) + REDUCAO DE EXPOENTE / TORRE DE POTENCIAS
================================================================================
O que faz e propriedades uteis:
- phi(n) = quantidade de inteiros k em [1, n] coprimos com n (gcd(k, n) == 1).
- Teorema de Euler: se gcd(a, m) == 1, entao a^phi(m) === 1 (mod m).
- Ordem multiplicativa de 'a' mod 'm' (menor k > 0 com a^k === 1): SEMPRE divide phi(m)!
- Identidade de Gauss: sum_{d | n} phi(d) = n  (otima p/ somatorios com gcd!).
- Soma de GCDs: sum_{i=1..n} gcd(i, n) = sum_{d | n} d * phi(n / d).

REDUCAO GERAL DE EXPOENTE (mesmo quando gcd(a, m) != 1!):
  Para QUALQUER a, m >= 1 e expoente b >= phi(m):
    a^b === a^(b % phi(m) + phi(m))  (mod m)
  Cuidado: esquecer o '+ phi(m)' quando gcd(a, m) != 1 causa WA!
================================================================================
*/

// 1. Phi de um unico numero n - Tempo: O(sqrt(n)) | Espaco: O(1)
ll euler_phi(ll n) {
    if (n <= 0) return 0;
    ll ans = n;
    for (ll p = 2; p <= n / p; p++) {
        if (n % p == 0) {
            while (n % p == 0) n /= p;
            ans -= ans / p;
        }
    }
    if (n > 1) ans -= ans / n;
    return ans;
}

// 2. Crivo de Phi para todo k em [0, n] - Tempo: O(N log log N) | Espaco: O(N)
vector<int> phi_sieve(int n) {
    vector<int> phi(n + 1);
    iota(phi.begin(), phi.end(), 0);
    for (int i = 2; i <= n; i++) {
        if (phi[i] == i) { // 'i' e primo
            for (int j = i; j <= n; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }
    return phi;
}

// Helper interno: reduz x mod m preservando a informacao se x >= m ("capped mod")
ll shrink_exp(u128 x, ll m) {
    return (ll)(x < (u128)m ? x : x % m + m);
}

ll fpow_capped(ll base, ll exp, ll mod) {
    ll ans = shrink_exp(1, mod);
    ll b = shrink_exp(base, mod);
    while (exp > 0) {
        if (exp & 1) ans = shrink_exp((u128)ans * b, mod);
        b = shrink_exp((u128)b * b, mod);
        exp >>= 1;
    }
    return ans;
}

// 3. Expoente Gigante em String: calcula a^(exp_str) mod m para QUALQUER m >= 1
//    (funciona mesmo quando m nao e primo e gcd(a, m) != 1!) - O(sqrt(m) + |exp_str|)
ll pow_huge_exp(ll a, const string& exp_str, ll m) {
    if (m == 1) return 0;
    ll p = euler_phi(m);
    ll exp = 0;
    bool ge_phi = false;
    for (char c : exp_str) {
        exp = exp * 10 + (c - '0');
        if (exp >= p) {
            exp %= p;
            ge_phi = true;
        }
    }
    if (ge_phi) exp += p;
    return fpow_capped(a, exp, m) % m;
}

// 4. Torre de Potencias: calcula a[0]^(a[1]^(a[2]^...)) mod m - O(sqrt(m) * log(m))
//    Nota: phi(phi(...(m))) cai para 1 em no maximo O(log m) passos, independente do tamanho de 'a'!
//    Convencao matematica padrao: x^0 = 1 (inclusive 0^0 = 1). Requer a[i] >= 0.
ll power_tower(const vector<ll>& a, ll m) {
    if (m == 1) return 0;
    if (a.empty()) return 1 % m;

    auto solve = [&](auto& self, size_t idx, ll mod) -> ll {
        if (idx == a.size() - 1) return shrink_exp(a[idx], mod);
        if (mod == 1) {
            // Sub-torre vale 0 <=> quantidade de zeros consecutivos a partir de idx for impar
            size_t z = 0;
            while (idx + z < a.size() && a[idx + z] == 0) z++;
            return (z % 2 == 1) ? 0 : 1;
        }
        ll p = euler_phi(mod);
        ll e = self(self, idx + 1, p);
        return fpow_capped(a[idx], e, mod);
    };

    return solve(solve, 0, m) % m;
}
