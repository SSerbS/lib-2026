#include <bits/stdc++.h>
using namespace std;

/*
 * Utilidade:
 *   Conta o número de subconjuntos de um vetor que possuem soma exata `s`,
 *   para todo 0 <= s <= max_sum (variação de contagem da Mochila 0/1).
 *   Ideal para problemas de particionamento, contagem de combinações e DP de somas.
 *
 * Contrato:
 *   - Pré-condições:
 *       * `max_sum >= 0`.
 *       * `MOD > 0` (preferencialmente primo ou <= 10^9 + 9 para evitar overflow na soma).
 *       * Elementos negativos ou maiores que `max_sum` são ignorados silenciosamente.
 *   - Parâmetros:
 *       * `a`: vetor de pesos inteiros (cada elemento pode ser usado no máximo uma vez).
 *       * `max_sum`: soma máxima de interesse.
 *   - Retorno:
 *       * `vector<int> dp` de tamanho `max_sum + 1`, onde `dp[s]` é a quantidade de
 *         subconjuntos de `a` com soma exata `s`, módulo `MOD`.
 *   - Observação:
 *       * Zeros em `a` dobram corretamente todas as contagens.
 *
 * Complexidade:
 *   - Tempo:  O(N * min(max_sum, soma_total))
 *   - Espaço: O(max_sum)
 */
template <int MOD = 1000000007>
vector<int> subset_sum_count(const vector<int>& a, int max_sum) {
    vector<int> dp(max_sum + 1, 0);
    dp[0] = 1;
    int cur_sum = 0;

    for (int x : a) {
        if (x < 0 || x > max_sum) continue;
        cur_sum = min(max_sum, cur_sum + x);
        for (int s = cur_sum; s >= x; s--) {
            dp[s] += dp[s - x];
            if (dp[s] >= MOD) dp[s] -= MOD;
        }
    }
    return dp;
}
