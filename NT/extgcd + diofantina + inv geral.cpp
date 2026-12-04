#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using i128 = __int128_t;

/*
================================================================================
         EUCLIDES ESTENDIDO + INVERSO GERAL + EQUACAO DIOFANTINA LINEAR
================================================================================
Para que serve:
1. Calcular inverso modular a^(-1) mod M quando M NAO e primo (basta gcd(a, M) == 1).
2. Resolver congruencias lineares: a * x === b (mod M) (ex: encontro em ciclos).
3. Achar uma ou TODAS as solucoes inteiras de a * x + b * y = c dentro de limites
   minx <= x <= maxx e miny <= y <= maxy (troco exato, passos em grade, etc.).
================================================================================
*/

// 1. Euclides Estendido - O(log(min(a, b)))
// Encontra (x, y) tais que a * x + b * y = gcd(|a|, |b|). Retorna g >= 0 sempre.
ll extgcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = (a >= 0 ? 1 : -1);
        y = 0;
        return llabs(a);
    }
    ll x1, y1;
    ll g = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return g;
}

// 2. Inverso Modular Geral - O(log mod)
// Funciona para QUALQUER mod >= 1 (primo ou composto!). Retorna -1 se gcd(a, mod) != 1.
ll mod_inv_general(ll a, ll mod) {
    if (mod <= 0) return -1;
    if (mod == 1) return 0;
    ll x, y;
    ll g = extgcd(a, mod, x, y);
    if (g != 1) return -1;
    return (x % mod + mod) % mod;
}

// 3. Congruencia Linear: resolve a * x === b (mod m) - O(log m)
// Retorna {x0, step}: todas as solucoes sao x = x0 + k * step (com 0 <= x0 < step).
// Retorna {-1, -1} se nao houver solucao. Existem g = m / step solucoes distintas mod m.
pair<ll, ll> solve_congruence(ll a, ll b, ll m) {
    a = (a % m + m) % m;
    b = (b % m + m) % m;
    ll x, y;
    ll g = extgcd(a, m, x, y);
    if (b % g != 0) return {-1, -1};
    ll step = m / g;
    ll x0 = (ll)((i128)(b / g) * x % step);
    if (x0 < 0) x0 += step;
    return {x0, step};
}

// 4A. Equacao Diofantina Linear: acha UMA solucao de a * x + b * y = c.
// Retorna false se nao existir solucao (quando gcd(a, b) nao divide c).
// Familia completa de solucoes: x = x0 + k * (b / g),  y = y0 - k * (a / g).
bool find_any_diophantine(ll a, ll b, ll c, ll& x0, ll& y0, ll& g) {
    if (a == 0 && b == 0) {
        if (c != 0) return false;
        x0 = y0 = g = 0;
        return true;
    }
    g = extgcd(a, b, x0, y0);
    if (c % g != 0) return false;
    x0 = (ll)((i128)x0 * (c / g));
    y0 = (ll)((i128)y0 * (c / g));
    return true;
}

// 4B. Conta quantas solucoes inteiras (x, y) de a * x + b * y = c existem no retangulo
//     minx <= x <= maxx  E  miny <= y <= maxy - O(log(min(a, b))).
ll count_diophantine_in_range(ll a, ll b, ll c, ll minx, ll maxx, ll miny, ll maxy) {
    if (minx > maxx || miny > maxy) return 0;
    if (a == 0 && b == 0) {
        return c == 0 ? (maxx - minx + 1) * (maxy - miny + 1) : 0;
    }
    if (a == 0) {
        if (c % b != 0) return 0;
        ll y = c / b;
        return (miny <= y && y <= maxy) ? (maxx - minx + 1) : 0;
    }
    if (b == 0) {
        if (c % a != 0) return 0;
        ll x = c / a;
        return (minx <= x && x <= maxx) ? (maxy - miny + 1) : 0;
    }

    ll x, y, g;
    if (!find_any_diophantine(a, b, c, x, y, g)) return 0;

    a /= g;
    b /= g;

    auto shift = [&](ll& cx, ll& cy, ll cnt) {
        cx += cnt * b;
        cy -= cnt * a;
    };

    int sign_a = (a > 0 ? 1 : -1);
    int sign_b = (b > 0 ? 1 : -1);

    // Empurra x para >= minx
    shift(x, y, (minx - x) / b);
    if (x < minx) shift(x, y, sign_b);
    if (x > maxx) return 0;
    ll lx1 = x;

    // Empurra x para <= maxx
    shift(x, y, (maxx - x) / b);
    if (x > maxx) shift(x, y, -sign_b);
    ll rx1 = x;

    // Empurra y para >= miny
    shift(x, y, -(miny - y) / a);
    if (y < miny) shift(x, y, -sign_a);
    if (y > maxy) return 0;
    ll lx2 = x;

    // Empurra y para <= maxy
    shift(x, y, -(maxy - y) / a);
    if (y > maxy) shift(x, y, sign_a);
    ll rx2 = x;

    if (lx2 > rx2) swap(lx2, rx2);
    ll lx = max(lx1, lx2);
    ll rx = min(rx1, rx2);
    if (lx > rx) return 0;
    return (rx - lx) / llabs(b) + 1;
}
