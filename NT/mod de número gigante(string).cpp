#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Modulo de Numero Gigante (String) - O(|num|)
// Suporta sinal opcional ('-' ou '+') e qualquer modulo 1 <= mod <= 10^17 sem overflow.
// Retorna valor sempre no intervalo [0, mod - 1].
ll mod_bigint(const string& num, ll mod) {
    ll res = 0;
    size_t start = 0;
    bool neg = false;

    if (!num.empty() && (num[0] == '-' || num[0] == '+')) {
        neg = (num[0] == '-');
        start = 1;
    }

    for (size_t i = start; i < num.size(); i++) {
        res = (res * 10 + (num[i] - '0')) % mod;
    }

    if (neg && res != 0) res = mod - res;
    return res;
}
