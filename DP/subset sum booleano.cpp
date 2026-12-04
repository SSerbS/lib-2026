#include <bits/stdc++.h>
using namespace std;

/*
 * Utilidade:
 *   Verifica quais somas `s` (0 <= s <= max_sum) podem ser formadas por algum
 *   subconjunto do vetor `a`. Usa `std::bitset` com despacho dinâmico por potências
 *   de 2 para obter aceleração de 64x sem desperdiçar tempo com tamanho fixo excessivo.
 *   Ideal quando apenas a viabilidade (sim/não) importa e `N * max_sum` é grande (~10^9).
 *
 * Contrato:
 *   - Pré-condições:
 *       * `0 <= max_sum < (1 << 21)` (~2 * 10^6). Para limites maiores, aumentar o teto
 *         do `if constexpr` (atenção ao limite de memória/stack).
 *       * Elementos <= 0 ou > `max_sum` são ignorados (zeros não alteram a alcançabilidade).
 *   - Parâmetros:
 *       * `a`: vetor de pesos inteiros (cada elemento pode ser usado no máximo uma vez).
 *       * `max_sum`: soma máxima de interesse.
 *   - Retorno:
 *       * `vector<bool> res` de tamanho `max_sum + 1`, onde `res[s]` é `true` se existe
 *         um subconjunto de `a` com soma exata `s`, e `false` caso contrário.
 *
 * Complexidade:
 *   - Tempo:  O(N * max_sum / 64)
 *   - Espaço: O(max_sum / 64)
 */
template <int LEN = 1>
vector<bool> subset_sum_bitset(const vector<int>& a, int max_sum) {
    if (max_sum >= LEN) {
        if constexpr (LEN < (1 << 21)) {
            return subset_sum_bitset<LEN * 2>(a, max_sum);
        }
    }

    assert(max_sum >= 0 && max_sum < LEN);
    bitset<LEN> bs;
    bs[0] = 1;
    for (int x : a) {
        if (x > 0 && x <= max_sum) {
            bs |= (bs << x);
        }
    }

    vector<bool> res(max_sum + 1);
    for (int s = 0; s <= max_sum; s++) {
        res[s] = bs[s];
    }
    return res;
}
