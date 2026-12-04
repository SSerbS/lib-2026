#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Testa se n eh primo via divisao por tentativa (otimizacao 6k +- 1).
// Seguro para n <= 10^14 (acima disso, use Miller-Rabin); trata n <= 1.
// is_prime(n) -> bool | Tempo: O(sqrt(n)/3), Espaco: O(1)
bool is_prime(ll n) {
  if (n < 2) return false;
  if (n == 2 || n == 3) return true;
  if (n % 2 == 0 || n % 3 == 0) return false;
  for (ll i = 5; i <= n / i; i += 6)
    if (n % i == 0 || n % (i + 2) == 0) return false;
  return true;
}
