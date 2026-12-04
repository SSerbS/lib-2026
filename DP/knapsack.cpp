#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr ll INF = 4e18; // Seguro contra overflow ao somar pesos/valores até ~1e18

/*
================================================================================
                          GUIA RÁPIDO DE ESCOLHA
================================================================================
| Variação               | Restrições típicas            | Complexidade       |
|------------------------|-------------------------------|--------------------|
| 1. 0/1 Clássica        | N * W <= 10^7                 | O(N * W)           |
| 2. 0/1 Reconstrução    | N * W <= 10^7 (espaço O(NW))  | O(N * W)           |
| 3. Estado Invertido    | W <= 10^9, N * sum(V) <= 10^7 | O(N * sum(V))      |
| 4. Unbounded           | N * W <= 10^7                 | O(N * W)           |
| 5. Bounded (Bin. Lift) | W * sum(log k_i) <= 10^7      | O(W * sum(log k))  |
| 6. Subset Sum (Bitset) | N * W <= 10^9 (booleano)      | O(N * W / 64)      |
| 7. Por Grupos (MCKP)   | W * total_itens <= 10^7       | O(W * total_itens) |
| 8. Meet-in-the-Middle  | N <= 40, W e V <= 10^18       | O(2^(N/2) * N)     |
================================================================================

================================================================================
                   LEMBRETES RÁPIDOS (PARA NÃO TRAVAR)
================================================================================
1. PESO "ATÉ W" vs PESO "EXATAMENTE W":
   - Até W (padrão):     fill(dp, 0);    -> resposta final: dp[W]
   - Exatamente W:       fill(dp, -INF); dp[0] = 0; -> resposta: dp[W] (checar != -INF)
   - Minimizar custo:    fill(dp, INF);  dp[0] = 0; -> usar min() nas transições.

2. VALORES NEGATIVOS:
   - Se val[i] pode ser negativo e o objetivo é peso <= W:
     Inicialize dp com -INF, coloque dp[0] = 0, faça as transições apenas quando
     dp[w - wt[i]] != -INF e retorne *max_element(dp.begin(), dp.end()).

3. DIREÇÃO DO LOOP DE PESO (1D DP):
   - w DIMINUINDO (W até wt[i]):  usa estado da iteração anterior -> item usado 1x (0/1).
   - w AUMENTANDO (wt[i] até W):  reutiliza estado da iteração atual -> item ilimitado.

4. CONTAGEM DE FORMAS (ORDEM DOS LOOPS):
   - Itens FORA, Peso DENTRO: COMBINAÇÕES ({1, 2} == {2, 1}).
   - Peso FORA, Itens DENTRO: PERMUTAÇÕES ({1, 2} != {2, 1}).

5. ARMADILHA DE PESO ZERO (wt[i] == 0):
   - Em 0/1: funciona normalmente.
   - Em Unbounded: se wt[i] == 0 e val[i] > 0, a resposta é infinita (trate antes!).
   - Em Contagem: cada item com peso 0 dobra o número de formas.

6. BOUNDED KNAPSACK DANDO TLE?
   - Se o fator log(cnt[i]) do Binary Lifting não passar no tempo, substitua por
     Bounded Knapsack com Monotonic Queue (Deque), que reduz para O(N * W) exato.
================================================================================
*/

namespace Knapsack {

// ============================================================================
// 1. 0/1 KNAPSACK (CLÁSSICA)
// ============================================================================
// Utilidade: Maximizar valor usando cada item no máximo 1 vez, sem exceder W.
// Assinatura: knapsack_01(capacidade, pesos, valores) -> valor máximo
// Complexidade: Tempo O(N * W) | Espaço O(W)
// Lembrete: Loop de peso DE TRÁS PARA FRENTE evita reusar o mesmo item.
ll knapsack_01(int W, const vector<int>& wt, const vector<ll>& val) {
    int n = wt.size();
    vector<ll> dp(W + 1, 0); // Para peso EXATO: troque 0 por -INF e faça dp[0] = 0
    for (int i = 0; i < n; i++) {
        for (int w = W; w >= wt[i]; w--) {
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
        }
    }
    return dp[W]; // Se valores negativos possíveis: retorne *max_element(dp.begin(), dp.end())
}

// ============================================================================
// 2. 0/1 KNAPSACK COM RECONSTRUÇÃO DOS ITENS
// ============================================================================
// Utilidade: Mesmo que a 0/1 clássica, mas retorna também os índices (0-based)
//            dos itens escolhidos na solução ótima.
// Assinatura: knapsack_01_reconstruct(W, wt, val) -> {valor_max, indices}
// Complexidade: Tempo O(N * W) | Espaço O(N * W)
// Lembrete: Exige matriz 2D (ou bitset de escolhas) para rastrear decisões.
//           Cuidado com limite de memória se N * W > 3e7 (use int ou bitset).
pair<ll, vector<int>> knapsack_01_reconstruct(int W, const vector<int>& wt, const vector<ll>& val) {
    int n = wt.size();
    vector<vector<ll>> dp(n + 1, vector<ll>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i - 1][w];
            if (w >= wt[i - 1]) {
                dp[i][w] = max(dp[i][w], dp[i - 1][w - wt[i - 1]] + val[i - 1]);
            }
        }
    }

    vector<int> chosen;
    int w = W;
    for (int i = n; i >= 1; i--) {
        // Se mudou em relação à linha anterior, o item (i - 1) foi obrigatoriamente pego
        if (dp[i][w] != dp[i - 1][w]) {
            chosen.push_back(i - 1);
            w -= wt[i - 1];
        }
    }
    reverse(chosen.begin(), chosen.end());
    return {dp[n][W], chosen};
}

// ============================================================================
// 3. 0/1 KNAPSACK COM ESTADO INVERTIDO (VALOR NO ESTADO)
// ============================================================================
// Utilidade: Quando a capacidade W é gigante (ex: 10^9), mas a soma de todos
//            os valores dos itens é pequena (ex: <= 10^5).
// Lógica: dp[v] = MENOR peso necessário para atingir exatamente o valor v.
// Assinatura: knapsack_inverted(capacidade_ll, pesos_ll, valores_int) -> valor_max
// Complexidade: Tempo O(N * sum(val)) | Espaço O(sum(val))
// Lembrete: Sempre checar (dp[v - val[i]] != INF) antes de somar wt[i] para evitar overflow.
int knapsack_inverted(ll W, const vector<ll>& wt, const vector<int>& val) {
    int n = wt.size();
    int max_v = 0;
    for (int v : val) max_v += v;

    vector<ll> dp(max_v + 1, INF);
    dp[0] = 0;

    for (int i = 0; i < n; i++) {
        for (int v = max_v; v >= val[i]; v--) {
            if (dp[v - val[i]] != INF) {
                dp[v] = min(dp[v], dp[v - val[i]] + wt[i]);
            }
        }
    }

    // Maior valor v cujo peso mínimo cabe na capacidade W
    for (int v = max_v; v >= 0; v--) {
        if (dp[v] <= W) return v;
    }
    return 0;
}

// ============================================================================
// 4. UNBOUNDED KNAPSACK (MOCHILA ILIMITADA)
// ============================================================================
// Utilidade: Cada item pode ser usado quantas vezes quiser (infinitas cópias).
// Assinatura: knapsack_unbounded(W, wt, val) -> valor máximo
// Complexidade: Tempo O(N * W) | Espaço O(W)
// Lembrete: Loop de peso DE FRENTE PARA TRÁS permite reusar o mesmo item.
//           Cuidado: assume wt[i] > 0.
ll knapsack_unbounded(int W, const vector<int>& wt, const vector<ll>& val) {
    int n = wt.size();
    vector<ll> dp(W + 1, 0);
    for (int i = 0; i < n; i++) {
        for (int w = wt[i]; w <= W; w++) {
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
        }
    }
    return dp[W];
}

// ============================================================================
// 4B. CONTAGEM DE FORMAS (COIN CHANGE: COMBINAÇÕES vs PERMUTAÇÕES)
// ============================================================================
// Utilidade: Contar de quantas formas é possível somar exatamente W (com repetição).
// Lembrete de ouro:
//   - Itens fora, Peso dentro -> COMBINAÇÕES (ordem não importa: {1,2} == {2,1})
//   - Peso fora, Itens dentro -> PERMUTAÇÕES (ordem importa: {1,2} != {2,1})
//   - Para contar formas SEM repetição (0/1), use Itens fora e Peso DE TRÁS PARA FRENTE.
ll count_combinations(int W, const vector<int>& coins, ll mod = 1e9 + 7) {
    vector<ll> dp(W + 1, 0);
    dp[0] = 1;
    for (int c : coins) {
        if (c <= 0) continue;
        for (int w = c; w <= W; w++) {
            dp[w] = (dp[w] + dp[w - c]) % mod;
        }
    }
    return dp[W];
}

ll count_permutations(int W, const vector<int>& coins, ll mod = 1e9 + 7) {
    vector<ll> dp(W + 1, 0);
    dp[0] = 1;
    for (int w = 1; w <= W; w++) {
        for (int c : coins) {
            if (c > 0 && w >= c) dp[w] = (dp[w] + dp[w - c]) % mod;
        }
    }
    return dp[W];
}

// ============================================================================
// 5. BOUNDED KNAPSACK (QUANTIDADE LIMITADA - BINARY LIFTING)
// ============================================================================
// Utilidade: Cada item i possui uma quantidade máxima disponível cnt[i].
// Lógica: Quebra cnt[i] em pacotes de potências de 2 (1, 2, 4, ..., resto) e
//         aplica 0/1 Knapsack. Qualquer quantidade em [0, cnt[i]] é representável.
// Assinatura: knapsack_bounded(W, wt, val, cnt) -> valor máximo
// Complexidade: Tempo O(W * sum(log(cnt[i]))) | Espaço O(W)
// Lembrete: Se der TLE por causa do log(cnt[i]), use Monotonic Queue (O(N * W)).
ll knapsack_bounded(int W, const vector<int>& wt, const vector<ll>& val, const vector<int>& cnt) {
    int n = wt.size();
    vector<ll> dp(W + 1, 0);

    for (int i = 0; i < n; i++) {
        int c = cnt[i];
        for (int k = 1; c > 0; k <<= 1) {
            int take = min(k, c);
            c -= take;
            ll nw = 1LL * wt[i] * take; // 1LL evita overflow se wt[i] * take > 2e9
            ll nv = val[i] * take;
            if (nw > W) continue;
            for (int w = W; w >= nw; w--) {
                dp[w] = max(dp[w], dp[w - nw] + nv);
            }
        }
    }
    return dp[W];
}

// ============================================================================
// 6. SUBSET SUM COM BITSET (OTIMIZAÇÃO /64)
// ============================================================================
// Utilidade: Descobrir todos os pesos exatos possíveis de formar (booleano).
//            Roda ~64x mais rápido que DP normal.
// Assinatura: subset_sum_bitset<MAX_PESO>(wt) -> bitset onde bit w == 1 se possível
// Complexidade: Tempo O(N * MAXW / 64) | Espaço O(MAXW / 64)
// Lembrete: MAXW deve ser constante em tempo de compilação. Para múltiplos itens
//           iguais, combine com Binary Lifting antes de passar para cá.
template <int MAXW>
bitset<MAXW + 1> subset_sum_bitset(const vector<int>& wt) {
    bitset<MAXW + 1> dp;
    dp[0] = 1;
    for (int w : wt) {
        dp |= (dp << w);
    }
    return dp;
}

// ============================================================================
// 7. GROUP / MULTIPLE-CHOICE KNAPSACK (MOCHILA POR GRUPOS)
// ============================================================================
// Utilidade: Itens divididos em grupos. Você pode escolher NO MÁXIMO 1 item
//            de cada grupo.
// Assinatura: knapsack_groups(W, groups) onde groups[g] = vector<{peso, valor}>
// Complexidade: Tempo O(W * total_de_itens) | Espaço O(W)
// Lembrete: Loop de peso W (trás para frente) fica FORA do loop dos itens do
//           grupo, garantindo no máximo 1 escolha por grupo.
//           Se for OBRIGATÓRIO escolher exatamente 1 item por grupo, use um
//           vetor next_dp(W + 1, -INF) por grupo em vez de atualizar in-place.
ll knapsack_groups(int W, const vector<vector<pair<int, ll>>>& groups) {
    vector<ll> dp(W + 1, 0);
    for (const auto& group : groups) {
        for (int w = W; w >= 0; w--) {
            for (auto [wt, val] : group) {
                if (w >= wt) {
                    dp[w] = max(dp[w], dp[w - wt] + val);
                }
            }
        }
    }
    return dp[W];
}

// ============================================================================
// 8. MEET-IN-THE-MIDDLE KNAPSACK (PESOS E VALORES GIGANTES, N <= 40)
// ============================================================================
// Utilidade: Quando W e val[i] são enormes (até ~10^18), inviabilizando DP por
//            peso ou valor, mas N <= 40.
// Lógica: Divide os itens em duas metades, gera todos os subconjuntos válidos
//         de cada metade, filtra pares dominados na direita e faz busca binária.
// Assinatura: knapsack_mitm(W, wt, val) -> valor máximo (assume wt[i] >= 0)
// Complexidade: Tempo O(N * 2^(N/2)) | Espaço O(2^(N/2))
ll knapsack_mitm(ll W, const vector<ll>& wt, const vector<ll>& val) {
    int n = wt.size();
    int mid = n / 2;

    auto gen = [&](int l, int r) {
        int len = r - l;
        vector<pair<ll, ll>> res;
        res.reserve(1 << len);
        for (int mask = 0; mask < (1 << len); mask++) {
            ll sw = 0, sv = 0;
            bool ok = true;
            for (int i = 0; i < len; i++) {
                if ((mask >> i) & 1) {
                    sw += wt[l + i];
                    sv += val[l + i];
                    if (sw > W) { ok = false; break; }
                }
            }
            if (ok) res.emplace_back(sw, sv);
        }
        return res;
    };

    auto L = gen(0, mid);
    auto R = gen(mid, n);
    sort(R.begin(), R.end());

    // Remove estados dominados: mantém pesos e valores estritamente crescentes
    vector<pair<ll, ll>> cleanR;
    cleanR.reserve(R.size());
    for (auto [w, v] : R) {
        if (!cleanR.empty() && cleanR.back().first == w) {
            cleanR.back().second = max(cleanR.back().second, v);
        } else if (cleanR.empty() || v > cleanR.back().second) {
            cleanR.emplace_back(w, v);
        }
    }

    ll ans = -INF;
    for (auto [wL, vL] : L) {
        ll rem = W - wL;
        auto it = upper_bound(cleanR.begin(), cleanR.end(), make_pair(rem, INF));
        if (it != cleanR.begin()) {
            ans = max(ans, vL + prev(it)->second);
        }
    }
    return ans;
}

} // namespace Knapsack
