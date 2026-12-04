using ll = long long;
using ull = uint64_t;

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

// 1. HASH DE MULTISETS EM PREFIXOS E SUBARRAYS — O(N) build, O(1) query
struct PrefixMultisetHash {
    vector<ull> pref; // pref[k] = hash do multiset a[0..k-1]

    PrefixMultisetHash() = default;

    template <typename T>
    PrefixMultisetHash(const T& a) : pref(a.size() + 1, 0) {
        for (int i = 0; i < (int)a.size(); i++) {
            pref[i + 1] = pref[i] + SplitMix::hash(a[i]);
        }
    }

    // Hash do multiset formado pelos primeiros 'len' elementos: a[0..len-1]
    ull prefix(int len) const { return pref[len]; }

    // Bônus: hash do multiset no intervalo [l, r) (0-indexed, r exclusivo)
    ull range(int l, int r) const { return pref[r] - pref[l]; }
};

// 2. HASH DE MULTISET DINÂMICO — O(1) para inserir/remover
struct DynamicMultisetHash {
    ull h = 0;
    int sz = 0;

    // Se tiver certeza de que 'x' existe ao chamar erase(), não precisa de unordered_map
    void insert(ll x) {
        h += SplitMix::hash(x);
        sz++;
    }

    void erase(ll x) {
        h -= SplitMix::hash(x);
        sz--;
    }

    int size() const { return sz; }
    bool operator==(const DynamicMultisetHash& o) const {
        return h == o.h && sz == o.sz;
    }
};

PrefixMultisetHash ha(a), hb(b);

// Comparando prefixos (igual ao seu exemplo)
while (q--) {
    int x, y;
    cin >> x >> y;
    cout << (ha.prefix(x) == hb.prefix(y) ? "Yes\n" : "No\n");
}

// Comparando subarrays arbitrários a[l1..r1) e b[l2..r2)
// bool same = (ha.range(l1, r1) == hb.range(l2, r2));

Dica de uso: Se no DynamicMultisetHash você puder tentar remover um elemento que não está no multiset, adicione um unordered_map<ll, int, SplitMix> freq; para checar if (freq[x] > 0) antes de subtrair do hash.