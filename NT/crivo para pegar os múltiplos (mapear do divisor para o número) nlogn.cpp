#include <bits/stdc++.h>
using namespace std;

// Crivo de multiplos: para cada divisor d em [1, M], conta quantos
// elementos de 'a' sao multiplos de d (trata duplicatas via freq[]).
// Exige 0 <= a[i] <= M; se precisar listar os indices/valores, troque
// mult[d] += freq[j] por push_back (cuidado com memoria se M > 1e6).
// count_multiples(a, M) -> vector<int> | Tempo: O(N + M log M), O(M)
vector<int> count_multiples(const vector<int>& a, int M) {
  vector<int> freq(M + 1, 0), mult(M + 1, 0);
  for (int x : a) if (x >= 1 && x <= M) freq[x]++;
  for (int d = 1; d <= M; d++)
    for (int j = d; j <= M; j += d)
      mult[d] += freq[j];
  return mult;
}

// Maior GCD entre quaisquer dois elementos de 'a' (com 1 <= a[i] <= M).
// Varre d de M ate 1; o primeiro com >= 2 multiplos no array e a resp.
// max_pair_gcd(a, M) -> int | Tempo: O(N + M log M), Espaco: O(M)
int max_pair_gcd(const vector<int>& a, int M) {
  vector<int> freq(M + 1, 0);
  for (int x : a) if (x >= 1 && x <= M) freq[x]++;
  for (int d = M; d >= 1; d--) {
    int cnt = 0;
    for (int j = d; j <= M; j += d) {
      cnt += freq[j];
      if (cnt >= 2) return d;
    }
  }
  return 1;
}
