#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Crivo de menor fator primo (SPF) para [0, n].
// Seguro contra overflow em i*i via cast para ll; lpf[p] == p se primo.
// build_spf(n) -> vector<int> | Tempo: O(N log log N), Espaco: O(N)
vector<int> build_spf(int n) {
  vector<int> spf(n + 1, 0);
  for (int i = 2; i <= n; i++) {
    if (spf[i] != 0) continue;
    spf[i] = i;
    for (ll j = 1LL * i * i; j <= n; j += i)
      if (spf[j] == 0) spf[j] = i;
  }
  return spf;
}

// Fatoracao prima de x em pares {primo, expoente} usando SPF.
// Exige 1 <= x < spf.size(); retorna vazio para x <= 1.
// factorize(x, spf) -> vector<pair<int,int>> | Tempo: O(log x), O(log x)
vector<pair<int, int>> factorize(int x, const vector<int>& spf) {
  vector<pair<int, int>> f;
  while (x > 1) {
    int p = spf[x], e = 0;
    while (x % p == 0) x /= p, e++;
    f.push_back({p, e});
  }
  return f;
}

// Gera todos os divisores de x a partir do SPF (nao ordenados).
// Alternativa leve em memoria ao divisor_sieve quando N > 1e6.
// get_divisors(x, spf) -> vector<int> | Tempo: O(log x + d(x)), O(d(x))
vector<int> get_divisors(int x, const vector<int>& spf) {
  vector<int> divs = {1};
  for (auto [p, e] : factorize(x, spf)) {
    int sz = (int)divs.size();
    ll pw = 1;
    for (int k = 0; k < e; k++) {
      pw *= p;
      for (int i = 0; i < sz; i++)
        divs.push_back((int)(divs[i] * pw));
    }
  }
  return divs;
}
