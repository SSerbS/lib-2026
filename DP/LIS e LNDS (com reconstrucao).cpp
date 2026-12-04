#include <bits/stdc++.h>
using namespace std;

using ll = long long;

/*
================================================================================
                        DICAS E REDUCOES CLASSICAS DE LIS
================================================================================
1. Estritamente crescente (<):     use lower_bound (strictly_increasing = true).
2. Nao-decrescente / LNDS (<=):    use upper_bound (strictly_increasing = false).
3. Decrescente (LDS / LNIS):       negue os elementos (-a[i]) ou inverta o array.
4. Min ops p/ deixar estritamente crescente (mudando valores p/ inteiros):
   -> Crie b[i] = a[i] - i e a resposta e N - LNDS(b)  (cuidado se exigir b[i] >= 1).
5. Teorema de Dilworth (particionar array no menor numero de subsequencias):
   - Minimo de subseqs NAO-CRESCENTES (>=) para cobrir 'a'     == tamanho da LIS (<).
   - Minimo de subseqs ESTRITAMENTE DECRESCENTES (>) p/ cobrir == tamanho da LNDS (<=).
================================================================================
*/

// Tamanho da LIS ou LNDS - O(N log N) tempo | O(N) espaco.
// Atencao: o vetor 'tails' NAO contem a subsequencia valida, apenas os menores finais!
int lis_length(const vector<ll>& a, bool strictly_increasing = true) {
    vector<ll> tails;
    for (ll x : a) {
        auto it = strictly_increasing
                      ? lower_bound(tails.begin(), tails.end(), x)
                      : upper_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return tails.size();
}

// LIS ou LNDS com Reconstrucao Exata - O(N log N) tempo | O(N) espaco.
// Retorna os INDICES (0-based) da subsequencia otima (para valores: a[idx]).
vector<int> lis_reconstruct(const vector<ll>& a, bool strictly_increasing = true) {
    int n = a.size();
    if (n == 0) return {};

    vector<ll> tails_val;      // Menor valor final de uma subseq de tamanho len + 1
    vector<int> tails_idx;     // Indice original desse menor valor final
    vector<int> parent(n, -1); // Indice do elemento anterior na subsequencia

    for (int i = 0; i < n; i++) {
        int pos = strictly_increasing
                      ? (lower_bound(tails_val.begin(), tails_val.end(), a[i]) - tails_val.begin())
                      : (upper_bound(tails_val.begin(), tails_val.end(), a[i]) - tails_val.begin());

        if (pos == (int)tails_val.size()) {
            tails_val.push_back(a[i]);
            tails_idx.push_back(i);
        } else {
            tails_val[pos] = a[i];
            tails_idx[pos] = i;
        }

        if (pos > 0) parent[i] = tails_idx[pos - 1];
    }

    vector<int> seq;
    for (int cur = tails_idx.back(); cur != -1; cur = parent[cur]) {
        seq.push_back(cur);
    }
    reverse(seq.begin(), seq.end());
    return seq;
}
