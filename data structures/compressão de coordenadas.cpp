#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Compressao de coordenadas 0-indexed (mapeia valores para 0..size()-1).
// Armadilha: id(x) usa lower_bound (retorna pos de insercao se x ausente).
// CoordCompress<T>(v), id(x), val(i) | Build O(N log N), id O(log N)
template <class T = ll>
struct CoordCompress {
  vector<T> xs;

  CoordCompress() = default;
  CoordCompress(vector<T> v) : xs(move(v)) {
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
  }
  int id(const T& x) const {
    return (int)(lower_bound(xs.begin(), xs.end(), x) - xs.begin());
  }
  const T& val(int i) const { return xs[i]; }
  int size() const { return (int)xs.size(); }
};

// Une intervalos fechados [l, r] (exige l <= r). Se touch=true, tambem
// une inteiros adjacentes (ex: [1,2] e [3,4] -> [1,4]). Retorna ordenado.
// merge_intervals(v, touch) -> vector<pair<ll,ll>> | O(N log N), O(N)
vector<pair<ll, ll>> merge_intervals(
  vector<pair<ll, ll>> v, bool touch = false) {
  sort(v.begin(), v.end());
  vector<pair<ll, ll>> res;
  for (auto [l, r] : v) {
    if (res.empty() || res.back().second + touch < l)
      res.push_back({l, r});
    else
      res.back().second = max(res.back().second, r);
  }
  return res;
}
