#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace std;
using namespace __gnu_pbds;

using ll = long long;
using ull = uint64_t;

// Hash anti-hack (splitmix64) p/ chaves inteiras; seed aleatoria por run.
// Evita TLE por colisao adversarial em unordered_map no Codeforces.
// SplitMix::hash(x) / SplitMix()(x) | Tempo: O(1), Espaco: O(1)
struct SplitMix {
  static ull hash(ull x) {
    static const ull S =
      chrono::steady_clock::now().time_since_epoch().count();
    x += S + 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
  }
  size_t operator()(ull x) const { return hash(x); }
};

// Hash seguro para pair<A, B> de inteiros usando SplitMix (evita colisao
// simetrica (a,b) == (b,a) de XOR simples). Use como 3o arg em umap/hmap.
// PairHash()(pair) -> size_t | Tempo: O(1), Espaco: O(1)
struct PairHash {
  template <class A, class B>
  size_t operator()(const pair<A, B>& p) const {
    ull h1 = SplitMix::hash((ull)p.first);
    ull h2 = SplitMix::hash((ull)p.second);
    return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
  }
};

// Hash map STL seguro. Sempre chame m.reserve(n); m.max_load_factor(0.25);
// antes de inserir para reduzir colisoes e evitar rehash.
// umap<K, V, H> | Tempo: O(1) esperado, Espaco: O(N)
template <class K, class V, class H = SplitMix>
using umap = unordered_map<K, V, H>;

// gp_hash_table PBDS (2-3x mais rapida que unordered_map; somente GCC).
// Nao tem .count() nem .reserve(); use m.find(k) != m.end() p/ checar.
// hmap<K, V, H> | Tempo: O(1) esperado, Espaco: O(N)
template <class K, class V, class H = SplitMix>
using hmap = gp_hash_table<K, V, H>;
