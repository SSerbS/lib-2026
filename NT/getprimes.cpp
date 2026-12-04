#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Fatoracao prima em pares {primo, expoente} - Tempo: O(sqrt(n)) | Espaco: O(omega(n))
// Seguro ate n <= 10^14 (acima disso, use Pollard's Rho). Usa i <= n / i sem overflow.
vector<pair<ll, int>> getprimes(ll n) {
    vector<pair<ll, int>> primes;
    if (n <= 1) return primes;

    if (n % 2 == 0) {
        int cnt = 0;
        while (n % 2 == 0) n /= 2, cnt++;
        primes.emplace_back(2, cnt);
    }

    for (ll i = 3; i <= n / i; i += 2) {
        if (n % i == 0) {
            int cnt = 0;
            while (n % i == 0) n /= i, cnt++;
            primes.emplace_back(i, cnt);
        }
    }

    if (n > 1) primes.emplace_back(n, 1);
    return primes;
}
