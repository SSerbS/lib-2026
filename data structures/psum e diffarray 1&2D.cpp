#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Conta subarrays [l, r] com soma exata k; aceita negativos (0-indexed).
// Troque map por hmap (custom_hash.cpp) para baixar para O(N) esperado.
// subarrays_sum_k(a, k) -> ll | Tempo: O(N log N), Espaco: O(N)
ll subarrays_sum_k(const vector<ll>& a, ll k) {
  map<ll, ll> cnt;
  cnt[0] = 1;
  ll ps = 0, ans = 0;
  for (ll x : a) {
    ps += x;
    if (auto it = cnt.find(ps - k); it != cnt.end()) ans += it->second;
    cnt[ps]++;
  }
  return ans;
}

// Prefix Sum 2D: soma da submatriz [r1..r2] x [c1..c2] (0-idx inclusivo).
// Retorna 0 se r1 > r2 ou c1 > c2. Exige 0 <= r1,r2 < n e 0 <= c1,c2 < m.
// Atencao a overflow se N * M * max|g| > 9e18.
// Pref2D(grid), query(r1, c1, r2, c2) | Build O(NM), Query O(1), O(NM)
struct Pref2D {
  int n, m;
  vector<vector<ll>> p;

  Pref2D(const vector<vector<ll>>& g)
    : n((int)g.size()), m(n ? (int)g[0].size() : 0),
      p(n + 1, vector<ll>(m + 1, 0)) {
    for (int i = 0; i < n; i++)
      for (int j = 0; j < m; j++)
        p[i + 1][j + 1] = g[i][j] + p[i][j + 1] + p[i + 1][j] - p[i][j];
  }

  ll query(int r1, int c1, int r2, int c2) const {
    if (r1 > r2 || c1 > c2) return 0;
    return p[r2 + 1][c2 + 1] - p[r1][c2 + 1]
         - p[r2 + 1][c1] + p[r1][c1];
  }
};

// Difference Array 1D: adiciona v em [l, r] (0-idx inclusivo, 0<=l,r<n).
// Offline: faca todos os add() antes de chamar build() para reconstruir.
// Diff1D(n), add(l, r, v), build() | Update O(1), Build O(N), Espaco O(N)
struct Diff1D {
  int n;
  vector<ll> d;

  Diff1D(int n) : n(n), d(n + 1, 0) {}
  void add(int l, int r, ll v) {
    if (l <= r) d[l] += v, d[r + 1] -= v;
  }
  vector<ll> build() const {
    vector<ll> a(n);
    ll cur = 0;
    for (int i = 0; i < n; i++) a[i] = (cur += d[i]);
    return a;
  }
};

// Difference Array 2D: soma v em [r1..r2] x [c1..c2] (0-idx inclusivo).
// Exige 0 <= r1,r2 < n e 0 <= c1,c2 < m. Offline: build() apos os updates.
// Diff2D(n, m), add(r1, c1, r2, c2, v), build() | Upd O(1), Build O(NM)
struct Diff2D {
  int n, m;
  vector<vector<ll>> d;

  Diff2D(int n, int m) : n(n), m(m), d(n + 2, vector<ll>(m + 2, 0)) {}
  void add(int r1, int c1, int r2, int c2, ll v) {
    if (r1 > r2 || c1 > c2) return;
    d[r1][c1] += v;
    d[r2 + 1][c1] -= v;
    d[r1][c2 + 1] -= v;
    d[r2 + 1][c2 + 1] += v;
  }
  vector<vector<ll>> build() const {
    vector<vector<ll>> a(n, vector<ll>(m, 0));
    for (int i = 0; i < n; i++)
      for (int j = 0; j < m; j++) {
        ll v = d[i][j];
        if (i) v += a[i - 1][j];
        if (j) v += a[i][j - 1];
        if (i && j) v -= a[i - 1][j - 1];
        a[i][j] = v;
      }
    return a;
  }
};
