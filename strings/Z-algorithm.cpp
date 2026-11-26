// Z-Function: z[i] = LCP(s[0..n-1], s[i..n-1]), com z[0] = 0 — O(N)
vector<int> z_function(const string& s) {
    int n = (int)s.size();
    vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
    }
    return z;
}

// 1. String Matching: índices (0-based) onde o padrão p ocorre em s — O(N + M)
// Obs: '#' deve ser um caractere que não aparece em p nem em s
vector<int> z_match(const string& s, const string& p) {
    string t = p + '#' + s;
    auto z = z_function(t);
    vector<int> pos;
    int m = (int)p.size();
    for (int i = m + 1; i < (int)t.size(); i++) {
        if (z[i] == m) pos.push_back(i - m - 1);
    }
    return pos;
}

// 2. Bordas: tamanhos de todos os prefixos próprios que também são sufixos — O(N)
vector<int> z_borders(const string& s) {
    int n = (int)s.size();
    auto z = z_function(s);
    vector<int> res;
    for (int i = 1; i < n; i++) {
        if (i + z[i] == n) res.push_back(z[i]);
    }
    return res; // sai em ordem decrescente
}

// 3. Menor período (compressão): menor t tal que s = t + t + ... + t — O(N)
// Obs: remova "n % i == 0 &&" se o último bloco puder ficar incompleto (ex: "ababa" -> 2)
int z_period(const string& s) {
    int n = (int)s.size();
    auto z = z_function(s);
    for (int i = 1; i < n; i++) {
        if (n % i == 0 && i + z[i] == n) return i;
    }
    return n;
}

// 4. Frequência de prefixos: cnt[len] = quantas vezes s[0..len-1] ocorre em s — O(N)
vector<int> z_count_prefixes(const string& s) {
    int n = (int)s.size();
    auto z = z_function(s);
    vector<int> cnt(n + 1, 0);
    cnt[n] = 1; // inclui o próprio prefixo na posição 0
    for (int i = 1; i < n; i++) cnt[z[i]]++;
    for (int i = n - 1; i >= 1; i--) cnt[i] += cnt[i + 1];
    return cnt;
}

// 5. Comparar sufixo s[i..] com a string inteira s[0..] em O(1) (i > 0)
// Retorna: -1 se s[i..] < s, +1 se s[i..] > s
int z_cmp_suffix(const string& s, const vector<int>& z, int i) {
    int k = z[i];
    if (i + k == (int)s.size()) return -1; // s[i..] é prefixo próprio de s
    return s[i + k] < s[k] ? -1 : 1;
}

Dica de caderno: Se algum problema tiver entrada como vector<int> em vez de string, basta trocar const string& s por template <typename T> vector<int> z_function(const T& s) e, no z_match, usar um valor sentinela fora do domínio (como -1 ou INT_MIN) no lugar do '#'.
