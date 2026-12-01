struct Manacher {
    int n;
    vector<int> p; // p[i] = tamanho do maior palíndromo em s centrado em i na string transformada

    // Utilidade: Pré-processa todos os palíndromos (pares e ímpares) de s — O(N).
    // Contrato: Exige sep ausente em s; funciona para s vazia (n = 0).
    Manacher(const string& s, char sep = '#') : n((int)s.size()) {
        string t(2 * n + 1, sep);
        for (int i = 0; i < n; i++) t[2 * i + 1] = s[i];
        int m = (int)t.size();
        p.assign(m, 0);
        for (int i = 0, l = 0, r = -1; i < m; i++) {
            int k = (i > r) ? 0 : min(p[l + r - i], r - i);
            while (i - k - 1 >= 0 && i + k + 1 < m && t[i - k - 1] == t[i + k + 1]) k++;
            p[i] = k;
            if (i + k > r) l = i - k, r = i + k;
        }
    }

    // Utilidade: Verifica se a substring s[l..r] (0-based, inclusivo) é palíndromo — O(1).
    // Contrato: Exige 0 <= l <= r < n; retorna true se s[l..r] for palíndromo.
    bool is_pal(int l, int r) const {
        return p[l + r + 1] >= r - l + 1;
    }

    // Utilidade: Retorna {inicio, tamanho} da maior substring palíndroma de s — O(N).
    // Contrato: Retorna {0, 0} se s for vazia; em empate, retorna a mais à esquerda.
    pair<int, int> longest() const {
        int best = 0, center = 0;
        for (int i = 1; i < (int)p.size() - 1; i++) {
            if (p[i] > best) best = p[i], center = i;
        }
        return {(center - best) / 2, best};
    }

    // Utilidade: Conta o total de substrings palíndromas (não necessariamente distintas) em s — O(N).
    // Contrato: Retorna long long (até N*(N+1)/2); retorna 0 se s for vazia.
    long long count_all() const {
        long long ans = 0;
        for (int i = 1; i < (int)p.size() - 1; i++) ans += (p[i] + 1) / 2;
        return ans;
    }
};
