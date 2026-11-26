using ll = long long;
using ull = uint64_t;

// Se já estiver na sua lib (do Zobrist/unordered_map), não precisa repetir
struct SplitMix {
    inline static const ull SEED =
        chrono::steady_clock::now().time_since_epoch().count();

    static ull hash(ull x) {
        x += SEED + 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(ull x) const { return hash(x); }
};

// 1. HASH DE SETS EM PREFIXOS (caso do slide) — O(N) build, O(1) query
struct PrefixSetHash {
    vector<ull> pref; // pref[k] = hash do conjunto de elementos únicos em a[0..k-1]

    PrefixSetHash() = default;

    template <typename T>
    PrefixSetHash(const T& a) : pref(a.size() + 1, 0) {
        unordered_set<ll, SplitMix> seen;
        seen.reserve(a.size());
        for (int i = 0; i < (int)a.size(); i++) {
            pref[i + 1] = pref[i];
            if (seen.insert(a[i]).second) {
                pref[i + 1] ^= SplitMix::hash(a[i]);
            }
        }
    }

    // Hash do set formado pelos primeiros 'len' elementos: a[0..len-1] (0 <= len <= n)
    ull prefix(int len) const { return pref[len]; }
};

// 2. HASH DE SET DINÂMICO (inserir/remover elementos mantendo o hash em O(1))
struct DynamicSetHash {
    ull h = 0;
    unordered_set<ll, SplitMix> st;

    void insert(ll x) {
        if (st.insert(x).second) h ^= SplitMix::hash(x);
    }

    void erase(ll x) {
        if (st.erase(x)) h ^= SplitMix::hash(x);
    }

    bool contains(ll x) const { return st.count(x); }
    int size() const { return (int)st.size(); }
    bool operator==(const DynamicSetHash& o) const { return h == o.h; }
};


//uso como do slide
PrefixSetHash ha(a), hb(b);
while (q--) {
    int x, y;
    cin >> x >> y; // compara os x primeiros de A com os y primeiros de B
    cout << (ha.prefix(x) == hb.prefix(y) ? "Yes\n" : "No\n");
}
