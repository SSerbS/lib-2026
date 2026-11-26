// C++ 17+; get(l, r) é 0-indexado e inclusivo (s[l..r]). Se l > r, ele retorna 0 sem quebrar.

struct StringHash {
    static constexpr ll MOD = (1LL << 61) - 1;

    // Gerador e parâmetros compartilhados entre todas as instâncias
    inline static mt19937_64 rng{
        (uint64_t)chrono::steady_clock::now().time_since_epoch().count()
    };
    inline static ll P = uniform_int_distribution<ll>(1000000007, MOD - 2)(rng);
    inline static ll OFFSET = uniform_int_distribution<ll>(1, MOD - 2)(rng);
    inline static vector<ll> powP = {1};

    vector<ll> h; // h[i] = hash do prefixo de tamanho i (1-indexado)

    // --- Aritmética modular rápida mod (2^61 - 1) ---
    static ll add(ll a, ll b) {
        a += b;
        return a >= MOD ? a - MOD : a;
    }

    static ll sub(ll a, ll b) {
        a -= b;
        return a < 0 ? a + MOD : a;
    }

    static ll mul(ll a, ll b) {
        __int128_t c = (__int128_t)a * b;
        ll res = (c >> 61) + (c & MOD);
        return res >= MOD ? res - MOD : res;
    }

    // Normaliza qualquer elemento (char, int, ll, negativo ou 0) para [0, MOD-1]
    // O OFFSET aleatório impede que valores 0 quebrem comparações de tamanhos diferentes
    static ll norm(ll x) {
        if (x >= MOD || x <= -MOD) x %= MOD;
        if (x < 0) x += MOD;
        return add(x, OFFSET);
    }

    // Expande o vetor de potências apenas quando necessário
    static void ensure_pow(int n) {
        while ((int)powP.size() <= n) {
            powP.push_back(mul(powP.back(), P));
        }
    }

    StringHash() = default;

    // Aceita string, vector<int>, vector<ll>, etc. — O(N)
    template <typename T>
    StringHash(const T& s) : h(s.size() + 1, 0) {
        int n = (int)s.size();
        ensure_pow(n);
        for (int i = 0; i < n; i++) {
            h[i + 1] = add(mul(h[i], P), norm(s[i]));
        }
    }

    // Hash da substring inclusiva s[l..r] (0-indexado) — O(1)
    ll get(int l, int r) const {
        if (l > r) return 0;
        return sub(h[r + 1], mul(h[l], powP[r - l + 1]));
    }

    // Hash da sequência inteira — O(1)
    ll full() const {
        return h.empty() ? 0 : h.back();
    }

    // Hash da concatenação (A + B), dado H(A), H(B) e |B| — O(1) amortizado
    static ll concat(ll h1, ll h2, int len2) {
        ensure_pow(len2);
        return add(mul(h1, powP[len2]), h2);
    }
};

// 1. Checar se s[l..r] é palíndromo em O(1)
// Pré-requisito: StringHash sh(s), shRev(string(s.rbegin(), s.rend()));
bool is_pal(const StringHash& sh, const StringHash& shRev, int n, int l, int r) {
    return sh.get(l, r) == shRev.get(n - 1 - r, n - 1 - l);
}

// 2. LCP (Longest Common Prefix) entre a[i..na-1] e b[j..nb-1] em O(log N)
int lcp(const StringHash& ha, int i, int na, const StringHash& hb, int j, int nb) {
    int l = 0, r = min(na - i, nb - j);
    while (l < r) {
        int mid = (l + r + 1) / 2;
        if (ha.get(i, i + mid - 1) == hb.get(j, j + mid - 1)) l = mid;
        else r = mid - 1;
    }
    return l;
}

// 3. Comparação lexicográfica entre substrings s[l1..r1] e t[l2..r2] em O(log N)
// Retorna: -1 se s1 < s2, 0 se s1 == s2, +1 se s1 > s2
int cmp_substr(const string& s, const StringHash& hs, int l1, int r1,
               const string& t, const StringHash& ht, int l2, int r2) {
    int len1 = r1 - l1 + 1, len2 = r2 - l2 + 1;
    int k = lcp(hs, l1, r1 + 1, ht, l2, r2 + 1);
    if (k == min(len1, len2)) {
        if (len1 == len2) return 0;
        return len1 < len2 ? -1 : 1;
    }
    return s[l1 + k] < t[l2 + k] ? -1 : 1;
}

// 4. String Matching (Rabin-Karp): índices onde p ocorre em s — O(N + M)
vector<int> match_hash(const string& s, const string& p) {
    StringHash hs(s), hp(p);
    ll target = hp.full();
    int n = (int)s.size(), m = (int)p.size();
    vector<int> pos;
    for (int i = 0; i + m <= n; i++) {
        if (hs.get(i, i + m - 1) == target) pos.push_back(i);
    }
    return pos;
}

// 5. Hash de s removendo o caractere na posição i — O(1)
ll hash_without(const StringHash& sh, int n, int i) {
    return StringHash::concat(sh.get(0, i - 1), sh.get(i + 1, n - 1), n - 1 - i);
}

// 6. Hash de s trocando o caractere na posição i por c — O(1)
ll hash_replace(const StringHash& sh, int n, int i, ll c) {
    ll left = StringHash::concat(sh.get(0, i - 1), StringHash::norm(c), 1);
    return StringHash::concat(left, sh.get(i + 1, n - 1), n - 1 - i);
}

// 7. Hash de A repetida k vezes: H(A^k) para k <= 10^18 — O(log k)
// Usa fexp em P^len para não estourar memória tentando expandir powP até len*k
ll hash_repeat(ll h, int len, ll k) {
    StringHash::ensure_pow(len);
    ll res = 0, cur_h = h, cur_p = StringHash::powP[len];
    while (k > 0) {
        if (k & 1) res = StringHash::add(StringHash::mul(res, cur_p), cur_h);
        cur_h = StringHash::add(StringHash::mul(cur_h, cur_p), cur_h);
        cur_p = StringHash::mul(cur_p, cur_p);
        k >>= 1;
    }
    return res;
}
