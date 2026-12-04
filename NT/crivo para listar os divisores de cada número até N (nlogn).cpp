#include <bits/stdc++.h>
using namespace std;

// Lista todos os divisores de cada k em [1, n] em ordem crescente.
// Memoria: ~14M ints p/ n=1e6 (~70MB); se n > 1e6 ou ML apertado,
// use SPF + geracao de divisores sob demanda em O(d(x)).
// divisor_sieve(n) -> vector<vector<int>> | Tempo/Espaco: O(N log N)
vector<vector<int>> divisor_sieve(int n) {
  vector<vector<int>> divs(n + 1);
  for (int i = 1; i <= n; i++)
    for (int j = i; j <= n; j += i)
      divs[j].push_back(i);
  return divs;
}
