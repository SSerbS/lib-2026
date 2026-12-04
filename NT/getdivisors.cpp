#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Lista todos os divisores de n JÁ ORDENADOS - Tempo: O(sqrt(n)) | Espaco: O(d(n))
// Usa i <= n / i para evitar overflow em i * i mesmo para n ate 9 * 10^18.
vector<ll> getdivisors(ll n) {
    vector<ll> small_d, large_d;
    for (ll i = 1; i <= n / i; i++) {
        if (n % i == 0) {
            small_d.push_back(i);
            if (i != n / i) large_d.push_back(n / i);
        }
    }
    small_d.insert(small_d.end(), large_d.rbegin(), large_d.rend());
    return small_d;
}
