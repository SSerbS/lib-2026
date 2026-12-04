#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Crivo de Eratostenes - Tempo: O(N log log N) | Espaco: O(N)
// Retorna {lista_de_primos, is_prime} para o intervalo [0, n].
pair<vector<int>, vector<char>> sieve(int n) {
    vector<char> is_prime(n + 1, 1);
    if (n >= 0) is_prime[0] = 0;
    if (n >= 1) is_prime[1] = 0;

    vector<int> primes;
    for (int i = 2; i <= n; i++) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (ll j = 1LL * i * i; j <= n; j += i) {
                is_prime[j] = 0;
            }
        }
    }
    return {primes, is_prime};
}
