#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using i128 = __int128_t;

/*
================================================================================
        TEOREMA CHINES DO RESTO (CRT GERAL — COPRIMO E NAO-COPRIMO!)
================================================================================
O que faz:
  Resolve um sistema de congruencias simultaneas:
    x === r[0] (mod m[0])
    x === r[1] (mod m[1])
    ...
  Retorna o par {resto, lcm}, significando que TODAS as solucoes sao da forma:
    x === resto (mod lcm),  com 0 <= resto < lcm.
  Se o sistema for contraditorio (sem solucao), retorna {-1, -1}.

Para que serve:
- Sincronizacao de eventos periodicos / encontros em ciclos de permutacao.
- Calcular resposta modulo M composto quebrando em fatores primos p_i^k_i e juntando.
- Funciona mesmo quando gcd(m[i], m[j]) > 1 (testa compatibilidade r1 === r2 mod g)!
================================================================================
*/

ll extgcd_crt(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = 1; y = 0;
        return a;
    }
    ll x1, y1;
    ll g = extgcd_crt(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return g;
}

// Funde duas congruencias: x === r1 (mod m1) e x === r2 (mod m2) - O(log(min(m1, m2)))
// Requer m1 >= 1, m2 >= 1 e que lcm(m1, m2) caiba em long long.
pair<ll, ll> crt_merge(ll r1, ll m1, ll r2, ll m2) {
    if (m1 <= 0 || m2 <= 0) return {-1, -1};
    r1 = (r1 % m1 + m1) % m1;
    r2 = (r2 % m2 + m2) % m2;

    ll p, q;
    ll g = extgcd_crt(m1, m2, p, q); // m1 * p + m2 * q = g
    if ((r2 - r1) % g != 0) return {-1, -1}; // Incompativel!

    ll step = m2 / g;
    ll k = (ll)((i128)((r2 - r1) / g) * p % step);
    if (k < 0) k += step;

    ll lcm = m1 * step;
    ll res = (ll)((r1 + (i128)m1 * k) % lcm);
    return {res, lcm};
}

// Resolve um sistema completo de N congruencias x === r[i] (mod m[i]) - O(N log(lcm))
pair<ll, ll> crt_system(const vector<ll>& r, const vector<ll>& m) {
    ll cur_r = 0, cur_m = 1; // Neutro: x === 0 (mod 1)
    for (size_t i = 0; i < r.size(); i++) {
        tie(cur_r, cur_m) = crt_merge(cur_r, cur_m, r[i], m[i]);
        if (cur_m == -1) return {-1, -1};
    }
    return {cur_r, cur_m};
}
