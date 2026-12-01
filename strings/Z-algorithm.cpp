// Utilidade: Calcula z[i] = LCP(s[0..n-1], s[i..n-1]) para todo i — O(N).
// Contrato: Aceita string ou vector<T>; retorna vetor de tamanho N com z[0] = 0.
template <typename T>
vector<int> z_function(const T& s) {
    int n = (int)s.size();
    vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
    }
    return z;
}

// Utilidade: Encontra todas as posições 0-based onde o padrão p ocorre em s — O(N + M).
// Contrato: Exige p não-vazia e sep ausente em s e p; retorna índices em ordem crescente.
vector<int> z_match(const string& s, const string& p, char sep = '#') {
    string t = p + sep + s;
    auto z = z_function(t);
    vector<int> pos;
    int m = (int)p.size();
    for (int i = m + 1; i < (int)t.size(); i++) {
        if (z[i] == m) pos.push_back(i - m - 1);
    }
    return pos;
}

// Utilidade: Lista os tamanhos de todas as bordas (prefixo próprio == sufixo) de s — O(N).
// Contrato: Aceita string ou vector<T>; retorna tamanhos em ordem decrescente (vazio se não houver).
template <typename T>
vector<int> z_borders(const T& s) {
    int n = (int)s.size();
    auto z = z_function(s);
    vector<int> res;
    for (int i = 1; i < n; i++) {
        if (i + z[i] == n) res.push_back(z[i]);
    }
    return res;
}

// Utilidade: Acha o menor período exato t tal que s = t + t + ... + t — O(N).
// Contrato: Aceita string ou vector<T>; remova "n % i == 0 &&" se o último bloco puder ser incompleto.
template <typename T>
int z_period(const T& s) {
    int n = (int)s.size();
    auto z = z_function(s);
    for (int i = 1; i < n; i++) {
        if (n % i == 0 && i + z[i] == n) return i;
    }
    return n;
}

// Utilidade: Conta quantas vezes cada prefixo s[0..len-1] ocorre em s — O(N).
// Contrato: Aceita string ou vector<T>; retorna vetor cnt de tamanho N+1 com contagem em cnt[1..N].
template <typename T>
vector<int> z_count_prefixes(const T& s) {
    int n = (int)s.size();
    auto z = z_function(s);
    vector<int> cnt(n + 1, 0);
    cnt[n] = 1;
    for (int i = 1; i < n; i++) cnt[z[i]]++;
    for (int i = n - 1; i >= 1; i--) cnt[i] += cnt[i + 1];
    return cnt;
}

// Utilidade: Compara lexicograficamente o sufixo s[i..] com a string inteira s[0..] — O(1).
// Contrato: Exige z = z_function(s) e 1 <= i < s.size(); retorna -1 se s[i..] < s, +1 se s[i..] > s.
template <typename T>
int z_cmp_suffix(const T& s, const vector<int>& z, int i) {
    int k = z[i];
    if (i + k == (int)s.size()) return -1;
    return s[i + k] < s[k] ? -1 : 1;
}

// Utilidade: Retorna o tamanho do maior prefixo palíndromo de s — O(N).
// Contrato: Exige sep ausente em s; para maior sufixo palíndromo, passe reverse(s).
int z_longest_pal_prefix(const string& s, char sep = '#') {
    int n = (int)s.size();
    if (n == 0) return 0;
    string rev = s;
    reverse(rev.begin(), rev.end());
    string t = s + sep + rev;
    auto z = z_function(t);
    for (int i = n + 1; i < (int)t.size(); i++) {
        if (i + z[i] == (int)t.size()) return z[i];
    }
    return 0;
}

// Utilidade: Retorna o tamanho do maior sufixo de a que também é prefixo de b (overlap) — O(|a| + |b|).
// Contrato: Exige sep ausente em a e b; útil para concatenar strings minimizando o tamanho final.
int z_max_overlap(const string& a, const string& b, char sep = '#') {
    if (a.empty() || b.empty()) return 0;
    string t = b + sep + a;
    auto z = z_function(t);
    for (int i = (int)b.size() + 1; i < (int)t.size(); i++) {
        if (i + z[i] == (int)t.size()) return z[i];
    }
    return 0;
}

// Utilidade: Encontra posições 0-based onde p ocorre em s com até 1 caractere diferente — O(N + M).
// Contrato: Exige p não-vazia e sep ausente em s e p; retorna índices em ordem crescente.
vector<int> z_match_one_mismatch(const string& s, const string& p, char sep = '#') {
    int n = (int)s.size(), m = (int)p.size();
    if (m > n) return {};
    auto z1 = z_function(p + sep + s);
    string rs = s, rp = p;
    reverse(rs.begin(), rs.end());
    reverse(rp.begin(), rp.end());
    auto z2 = z_function(rp + sep + rs);
    vector<int> pos;
    for (int i = 0; i <= n - m; i++) {
        int pref = z1[m + 1 + i];
        int suf = z2[m + 1 + (n - i - m)];
        if (pref + suf >= m - 1) pos.push_back(i);
    }
    return pos;
}
