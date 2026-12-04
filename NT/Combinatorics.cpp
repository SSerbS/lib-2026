#include <bits/stdc++.h>
using namespace std;

using ll = long long;

/*
================================================================================
                    FORMULAS RAPIDAS DE COMBINATORIA (MOD PRIMO)
================================================================================
- Combinacao (ordem nao importa):     C(n, k) = n! / (k! * (n - k)!)
- Arranjo / Permutacao parcial:       P(n, k) = n! / (n - k)!
- Stars and Bars (m itens identicos em n caixas >= 0): C(m + n - 1, n - 1)
- Stars and Bars (m itens identicos em n caixas >= 1): C(m - 1, n - 1)
- Numero de Catalan (parenteses validos, BSTs, etc.):  C(2n, n) / (n + 1)
================================================================================
*/

const ll MOD = 1e9 + 7; // Deve ser PRIMO para usar inverso por Fermat (MOD - 2)

vector<ll> fact = {1}, invFact = {1};

ll norm_mod(ll a) {
    a %= MOD;
    return a < 0 ? a + MOD : a;
}

ll mod_add(ll a, ll b) { return norm_mod(norm_mod(a) + norm_mod(b)); }
ll mod_sub(ll a, ll b) { return norm_mod(norm_mod(a) - norm_mod(b)); }
ll mod_mul(ll a, ll b) { return (norm_mod(a) * norm_mod(b)) % MOD; }

ll fexp(ll a, ll b) {
    a = norm_mod(a);
    ll ret = 1;
    while (b > 0) {
        if (b & 1) ret = (ret * a) % MOD;
        a = (a * a) % MOD;
        b >>= 1;
    }
    return ret;
}

ll inv(ll a) {
    return fexp(a, MOD - 2);
}

// Pre-calculo em O(N) exato: faz APENAS UMA exponenciacao no topo e volta multiplicando!
// Tambem expande automaticamente sob demanda se binomial(n, k) receber n maior.
void precompute(int max_n) {
    int cur = (int)fact.size() - 1;
    if (max_n <= cur) return;

    fact.resize(max_n + 1);
    invFact.resize(max_n + 1);

    for (int i = cur + 1; i <= max_n; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }
    invFact[max_n] = inv(fact[max_n]);
    for (int i = max_n; i > cur; i--) {
        invFact[i - 1] = (invFact[i] * i) % MOD;
    }
}

ll binomial(int n, int k) {
    if (k < 0 || k > n) return 0;
    if (n >= (int)fact.size()) precompute(max(n, 2 * (int)fact.size()));
    return (((fact[n] * invFact[k]) % MOD) * invFact[n - k]) % MOD;
}

ll perm(int n, int k) {
    if (k < 0 || k > n) return 0;
    if (n >= (int)fact.size()) precompute(max(n, 2 * (int)fact.size()));
    return (fact[n] * invFact[n - k]) % MOD;
}

ll stars_and_bars(int items, int bins) {
    if (items == 0 && bins == 0) return 1;
    if (items < 0 || bins <= 0) return 0;
    return binomial(items + bins - 1, bins - 1);
}

ll catalan(int n) {
    if (n < 0) return 0;
    return (binomial(2 * n, n) * inv(n + 1)) % MOD;
}
