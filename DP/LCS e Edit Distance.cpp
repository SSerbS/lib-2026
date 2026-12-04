#include <bits/stdc++.h>
using namespace std;

/*
================================================================================
                    LEMBRETES IMPORTANTES DE LCS & EDIT DISTANCE
================================================================================
1. N, M <= 10^5 (parece LCS, mas estoura O(N*M))?
   -> Se uma das sequencias tiver elementos DISTINTOS (ex: permutacao), mapeie cada
      valor pela posicao em que aparece na 1a sequencia e rode LIS em O(N log N)!
2. Minimo de insercoes + delecoes p/ igualar 's' e 't' (sem substituicao):
   -> Resposta = |s| + |t| - 2 * |LCS(s, t)|.
3. Maior Subsequencia Palindromica (LPS) de 's':
   -> Resposta = LCS(s, reverse(s)). Min insercoes p/ virar palindromo = |s| - LPS.
================================================================================
*/

// ============================================================================
// 1A. LCS COM RECONSTRUCAO DA STRING (AtCoder DP F) - O(N * M) tempo e espaco
// ============================================================================
string lcs_reconstruct(const string& s, const string& t) {
    int n = s.size(), m = t.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1]) dp[i][j] = dp[i - 1][j - 1] + 1;
            else dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    }

    string res;
    res.reserve(dp[n][m]);
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (s[i - 1] == t[j - 1]) {
            res.push_back(s[i - 1]);
            i--; j--;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }
    reverse(res.begin(), res.end());
    return res;
}

// ============================================================================
// 1B. TAMANHO DA LCS COM OTIMIZACAO DE MEMORIA - O(N * M) tempo | O(min(N, M)) espaco
// ============================================================================
int lcs_length(string s, string t) {
    if (s.size() < t.size()) swap(s, t);
    int n = s.size(), m = t.size();
    vector<int> dp(m + 1, 0), nxt(m + 1, 0);

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1]) nxt[j] = dp[j - 1] + 1;
            else nxt[j] = max(dp[j], nxt[j - 1]);
        }
        swap(dp, nxt);
    }
    return dp[m];
}

// ============================================================================
// 2. EDIT DISTANCE (LEVENSHTEIN) - O(N * M) tempo | O(M) espaco
// ============================================================================
// Menor custo para transformar 's' em 't' usando insercao, remocao e substituicao.
int edit_distance(const string& s, const string& t, int cost_ins = 1, int cost_del = 1, int cost_rep = 1) {
    int n = s.size(), m = t.size();
    vector<int> dp(m + 1), nxt(m + 1);
    for (int j = 0; j <= m; j++) dp[j] = j * cost_ins;

    for (int i = 1; i <= n; i++) {
        nxt[0] = i * cost_del;
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1]) {
                nxt[j] = dp[j - 1];
            } else {
                nxt[j] = min({
                    dp[j] + cost_del,     // Deletar s[i - 1]
                    nxt[j - 1] + cost_ins,// Inserir t[j - 1]
                    dp[j - 1] + cost_rep  // Substituir s[i - 1] -> t[j - 1]
                });
            }
        }
        swap(dp, nxt);
    }
    return dp[m];
}
