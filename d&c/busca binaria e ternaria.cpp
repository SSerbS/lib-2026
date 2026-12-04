#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ld = long double;

/*
================================================================================
              BUSCA BINARIA & BUSCA TERNARIA (INTEIRA E CONTINUA)
================================================================================
ARMADILHAS CLASSICAS EVITADAS AQUI:
1. Overflow no ponto medio: nunca faca (l + r) / 2! Use l + (r - l) / 2 (ou
   std::midpoint(l, r) no C++20, que nao da overflow nem para LLONG_MIN..LLONG_MAX).
2. Loop infinito em ponto flutuante: NUNCA use while (r - l > eps) quando coordenadas
   podem ser grandes (ex: 10^12, onde a precisao de 53 bits do double nao distingue
   vizinhos!). Use SEMPRE um for de ~80 a 100 iteracoes fixas!
3. Loop infinito / plato na Busca Ternaria Inteira: pare quando (hi - lo <= 3) e
   teste os <= 4 candidatos restantes num for simples.
   -> Dica de ouro: se f(x) for convexa/concava em inteiros e puder ter PLATO no otimo
      (mas nao longe dele), a Busca Binaria na derivada discreta f(x) <= f(x + 1)
      faz METADE das avaliacoes de f e nunca erra platos no minimo!
================================================================================
*/

// ============================================================================
// 1. BUSCA BINARIA EM INTEIROS (RESPOSTA MONOTONICA) - O(log(hi - lo))
// ============================================================================

// Padrao [F, F, ..., F, T, T, ..., T]:
// Retorna o MENOR x em [lo, hi] tal que pred(x) == true (ou hi + 1 se todos falsos).
template <class Pred>
ll first_true(ll lo, ll hi, Pred pred) {
    ll ans = hi + 1;
    while (lo <= hi) {
        ll mid = std::midpoint(lo, hi); // Equivalente seguro a lo + (hi - lo) / 2
        if (pred(mid)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return ans;
}

// Padrao [T, T, ..., T, F, F, ..., F]:
// Retorna o MAIOR x em [lo, hi] tal que pred(x) == true (ou lo - 1 se todos falsos).
template <class Pred>
ll last_true(ll lo, ll hi, Pred pred) {
    ll ans = lo - 1;
    while (lo <= hi) {
        ll mid = std::midpoint(lo, hi);
        if (pred(mid)) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return ans;
}

// ============================================================================
// 2. BUSCA BINARIA CONTINUA (PONTO FLUTUANTE) - 100 ITERACOES FIXAS
// ============================================================================
// Padrao [F, ..., F, T, ..., T]: menor x em [lo, hi] satisfazendo pred(x).
template <class Pred>
ld binary_search_real(ld lo, ld hi, Pred pred, int iters = 100) {
    for (int it = 0; it < iters; it++) {
        ld mid = lo + (hi - lo) / 2;
        if (pred(mid)) hi = mid;
        else lo = mid;
    }
    return lo + (hi - lo) / 2;
}

// ============================================================================
// 3A. BUSCA TERNARIA EM INTEIROS (FUNCAO ESTRITAMENTE UNIMODAL) - O(log(hi - lo))
// ============================================================================
// Minimiza f(x) convexa (decresce e depois cresce) no intervalo fechado [lo, hi].
// Retorna o par {menor_valor_f, x_otimo}. Para MAXIMIZAR concava: inverta '>' por '<'.
template <class Func>
auto ternary_min_int(ll lo, ll hi, Func f) -> pair<decltype(f(lo)), ll> {
    while (hi - lo > 3) {
        ll m1 = lo + (hi - lo) / 3;
        ll m2 = hi - (hi - lo) / 3;
        if (f(m1) > f(m2)) lo = m1 + 1;
        else hi = m2 - 1;
    }
    auto best_val = f(lo);
    ll best_x = lo;
    for (ll x = lo + 1; x <= hi; x++) {
        auto cur = f(x);
        if (cur < best_val) {
            best_val = cur;
            best_x = x;
        }
    }
    return {best_val, best_x};
}

template <class Func>
auto ternary_max_int(ll lo, ll hi, Func f) -> pair<decltype(f(lo)), ll> {
    while (hi - lo > 3) {
        ll m1 = lo + (hi - lo) / 3;
        ll m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) lo = m1 + 1;
        else hi = m2 - 1;
    }
    auto best_val = f(lo);
    ll best_x = lo;
    for (ll x = lo + 1; x <= hi; x++) {
        auto cur = f(x);
        if (cur > best_val) {
            best_val = cur;
            best_x = x;
        }
    }
    return {best_val, best_x};
}

// ============================================================================
// 3B. MINIMO CONVEXO EM INTEIROS VIA DERIVADA DISCRETA (2x MAIS RAPIDO + PLATOS!)
// ============================================================================
// Se f(x) e convexa em [lo, hi] (mesmo com plato de valores iguais no minimo!),
// f(x) <= f(x + 1) e monotonica [F, ..., F, T, ..., T]!
// Retorna {menor_valor_f, menor_x_otimo}.
template <class Func>
auto convex_min_int(ll lo, ll hi, Func f) -> pair<decltype(f(lo)), ll> {
    ll opt_x = first_true(lo, hi - 1, [&](ll x) {
        return f(x) <= f(x + 1);
    });
    // Se todos deram false, a funcao decresceu ate hi -> minimo esta em hi
    return {f(opt_x), opt_x};
}

// ============================================================================
// 4. BUSCA TERNARIA CONTINUA (PONTO FLUTUANTE) - 120 ITERACOES FIXAS
// ============================================================================
// Minimiza f(x) convexa em [lo, hi]. Para maximizar concava, troque '>' por '<'.
// Obs: (2/3)^120 ~ 10^-21; f(x) atinge precisao ~10^-18 e a coordenada x ~10^-9.
template <class Func>
pair<ld, ld> ternary_min_real(ld lo, ld hi, Func f, int iters = 120) {
    for (int it = 0; it < iters; it++) {
        ld m1 = lo + (hi - lo) / 3;
        ld m2 = hi - (hi - lo) / 3;
        if (f(m1) > f(m2)) lo = m1;
        else hi = m2;
    }
    ld x = lo + (hi - lo) / 2;
    return {f(x), x};
}
