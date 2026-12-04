#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr ll INF = 4e18;

/*
================================================================================
                    GUIA RAPIDO DE MODELOS DE BITMASK DP
================================================================================
| Modelo                        | Limite tipico    | Complexidade         |
|-------------------------------|------------------|----------------------|
| 1A. Matching N x N            | N <= 20          | O(N * 2^N)           |
| 1B. Matching M x N (N menor)  | N <= 15, M <= 50 | O(M * N * 2^N)       |
| 2A. Caminhos Hamiltonianos    | N <= 20          | O((N + M) * 2^N)     |
| 2B. Menor Caminho / TSP       | N <= 20          | O((N + M) * 2^N)     |
| 2C. Ciclos Hamiltonianos      | N <= 20          | O((N + M) * 2^N)     |
| 2D. Caminhos Simples (Undir)  | N <= 20          | O((N + M) * 2^N)     |
| 3.  Tornar Grafo DAG (MFAS)   | N <= 20          | O(N * 2^N)           |
| 4A. Pairing 2N sem ordem      | 2N <= 20         | O(N * 2^(2N))        |
| 4B. Pairing 2N com turno K    | 2N <= 18         | O(N^2 * 2^(2N))      |
| 5.  Grouping (Submascaras)    | N <= 15..16      | O(3^N)               |
================================================================================

TRUQUES ESSENCIAIS DE BIT:
- Menor bit ligado (valor):     int pivot = mask & -mask;
- Menor bit ligado (indice):    int lsb   = __builtin_ctz(mask);    // mask != 0
- Primeiro bit DESLIGADO (0):   int first_off = __builtin_ctz(~mask);
- Maior bit ligado (indice):    int msb   = 31 - __builtin_clz(mask); // mask != 0
- Quantidade de bits 1:         int cnt   = __builtin_popcount(mask);
- Iterar submascaras nao-vazias: for (int s = m; s; s = (s - 1) & m)
================================================================================
*/

namespace BitmaskDP {

// ============================================================================
// 1A. MATCHING / ATRIBUICAO QUADRADA (N x N) - O(N * 2^N)
// ============================================================================
// Ideia: O indice da pessoa atual nao precisa ir para o estado porque ele e
//        exatamente __builtin_popcount(mask) (quantas colunas ja foram usadas).
ll assignment_square(const vector<vector<ll>>& cost) {
    int n = cost.size();
    vector<ll> dp(1 << n, -INF);
    dp[0] = 0;

    for (int mask = 0; mask < (1 << n) - 1; mask++) {
        if (dp[mask] == -INF) continue;
        int row = __builtin_popcount(mask);
        for (int col = 0; col < n; col++) {
            if (!((mask >> col) & 1)) {
                int nxt = mask | (1 << col);
                dp[nxt] = max(dp[nxt], dp[mask] + cost[row][col]);
            }
        }
    }
    return dp[(1 << n) - 1];
}

// ============================================================================
// 1B. MATCHING RETANGULAR (M pessoas x N vagas, N <= 15, M <= 50) - O(M * N * 2^N)
// ============================================================================
// Ideia: Sempre coloque a MENOR dimensao (N) na bitmask! Cada pessoa pode ser
//        pulada ou alocada em uma vaga livre. Loop de mask DE TRAS PARA FRENTE
//        evita usar a mesma pessoa em duas vagas e mantem memoria O(2^N).
ll assignment_rectangular(const vector<vector<ll>>& happy) {
    int m = happy.size(), n = happy[0].size();
    vector<ll> dp(1 << n, -INF);
    dp[0] = 0;

    for (int person = 0; person < m; person++) {
        for (int mask = (1 << n) - 1; mask >= 0; mask--) {
            if (dp[mask] == -INF) continue;
            for (int rank = 0; rank < n; rank++) {
                if (!((mask >> rank) & 1)) {
                    int nxt = mask | (1 << rank);
                    dp[nxt] = max(dp[nxt], dp[mask] + happy[person][rank]);
                }
            }
        }
    }
    return *max_element(dp.begin(), dp.end()); // Se exigir preencher todas N vagas: retorne dp[(1 << n) - 1]
}

// ============================================================================
// 2A. CONTAGEM DE CAMINHOS HAMILTONIANOS (0 -> N - 1) - O((N + M) * 2^N)
// ============================================================================
// Vertices 0-indexados [0..n-1]. Conta caminhos que passam por todos os nos 1x.
ll count_hamiltonian_paths(int n, const vector<vector<int>>& adj, ll mod = 1e9 + 7) {
    int full = (1 << n) - 1;
    vector<vector<ll>> dp(1 << n, vector<ll>(n, 0));
    dp[1][0] = 1;

    for (int mask = 1; mask < full; mask++) {
        if (!(mask & 1)) continue;                    // Deve ter comecado em 0
        if (mask & (1 << (n - 1))) continue;          // Destino (n - 1) so pode ser o ultimo!
        for (int u = 0; u < n; u++) {
            if (!dp[mask][u]) continue;
            for (int v : adj[u]) {
                if (!((mask >> v) & 1)) {
                    int nxt = mask | (1 << v);
                    dp[nxt][v] = (dp[nxt][v] + dp[mask][u]) % mod;
                }
            }
        }
    }
    return dp[full][n - 1];
}

// ============================================================================
// 2B. MENOR CAMINHO HAMILTONIANO (DE QUALQUER ORIGEM) - O((N + M) * 2^N)
// ============================================================================
// Para TSP fechado (voltar ao inicio 0): inicialize apenas dp[1][0] = 0 e no
// final tome min_{u} (dp[full][u] + peso(u, 0)).
ll shortest_hamiltonian_path(int n, const vector<vector<pair<int, ll>>>& adj) {
    int full = (1 << n) - 1;
    vector<vector<ll>> dp(1 << n, vector<ll>(n, INF));
    for (int i = 0; i < n; i++) dp[1 << i][i] = 0;

    for (int mask = 1; mask < full; mask++) {
        for (int u = 0; u < n; u++) {
            if (dp[mask][u] == INF) continue;
            for (auto [v, w] : adj[u]) {
                if (!((mask >> v) & 1)) {
                    int nxt = mask | (1 << v);
                    dp[nxt][v] = min(dp[nxt][v], dp[mask][u] + w);
                }
            }
        }
    }
    return *min_element(dp[full].begin(), dp[full].end());
}

// ============================================================================
// 2C. CONTAGEM DE CICLOS HAMILTONIANOS - O((N + M) * 2^N)
// ============================================================================
// Armadilha evitada: Todo ciclo Hamiltoniano passa pelo vertice 0! Fixando 0
// como origem unica (dp[1][0] = 1), evitamos contar cada ciclo N vezes e nao
// precisamos guardar o vertice inicial no estado da DP.
ll count_hamiltonian_cycles(int n, const vector<vector<int>>& adj, bool directed) {
    int full = (1 << n) - 1;
    vector<vector<ll>> dp(1 << n, vector<ll>(n, 0));
    dp[1][0] = 1;

    for (int mask = 1; mask < full; mask++) {
        if (!(mask & 1)) continue;
        for (int u = 0; u < n; u++) {
            if (!dp[mask][u]) continue;
            for (int v : adj[u]) {
                if (!((mask >> v) & 1)) {
                    dp[mask | (1 << v)][v] += dp[mask][u];
                }
            }
        }
    }

    ll cycles = 0;
    for (int u = 0; u < n; u++) {
        if (!dp[full][u]) continue;
        for (int v : adj[u]) {
            if (v == 0) cycles += dp[full][u];
        }
    }
    if (!directed && n >= 3) cycles /= 2; // Desconta os 2 sentidos de giro do ciclo
    return cycles;
}

// ============================================================================
// 2D. CONTAGEM DE CAMINHOS SIMPLES EM GRAFO NAO-DIRECIONADO - O((N + M) * 2^N)
// ============================================================================
// Conta todos os caminhos simples com pelo menos 2 vertices (divide por 2 no fim
// pois cada caminho entre A e B e gerado nos dois sentidos: A->...->B e B->...->A).
ll count_simple_paths_undirected(int n, const vector<vector<int>>& adj) {
    vector<vector<ll>> dp(1 << n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) dp[1 << i][i] = 1;

    ll total = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        bool has_len = (__builtin_popcount(mask) >= 2);
        for (int u = 0; u < n; u++) {
            if (!dp[mask][u]) continue;
            if (has_len) total += dp[mask][u];
            for (int v : adj[u]) {
                if (!((mask >> v) & 1)) {
                    dp[mask | (1 << v)][v] += dp[mask][u];
                }
            }
        }
    }
    return total / 2;
}

// ============================================================================
// 3. TORNAR GRAFO DIRECIONADO EM DAG (MIN FEEDBACK ARC SET) - O(N * 2^N)
// ============================================================================
// Ideia: Constroi a ordenacao topologica da esquerda para a direita. Ao colocar
//        o no 'i' apos o conjunto 'mask', toda aresta i -> j com j em 'mask'
//        aponta para tras e deve ser removida: __builtin_popcount(out_mask[i] & mask).
int min_edges_to_dag(int n, const vector<pair<int, int>>& edges) {
    vector<int> out_mask(n, 0);
    for (auto [u, v] : edges) {
        if (u != v) out_mask[u] |= (1 << v); // Nota: grafo simples (sem multiarestas)
    }

    int full = (1 << n) - 1;
    vector<int> dp(1 << n, 1e9);
    dp[0] = 0;

    for (int mask = 0; mask < full; mask++) {
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) continue;
            int back_edges = __builtin_popcount(out_mask[i] & mask);
            dp[mask | (1 << i)] = min(dp[mask | (1 << i)], dp[mask] + back_edges);
        }
    }
    return dp[full];
}

// ============================================================================
// 4A. PAIRING DE 2N ELEMENTOS SEM ORDEM - O(N * 2^(2N))
// ============================================================================
// Ideia: Como a ordem dos pares nao importa, fixamos OBRIGATORIAMENTE o primeiro
//        elemento livre i = __builtin_ctz(~mask) e testamos apenas o par dele (j > i).
//        Isso corta o fator N! das permutacoes de pares e reduz a transicao para O(N)!
ll max_pairing_unordered(const vector<vector<ll>>& pair_score) {
    int total = pair_score.size(); // total = 2 * N (par)
    int full = (1 << total) - 1;
    vector<ll> dp(1 << total, -INF);
    dp[0] = 0;

    for (int mask = 0; mask < full; mask++) {
        if (dp[mask] == -INF) continue; // So mascaras com popcount par ficam != -INF
        int i = __builtin_ctz(~mask);   // Primeiro bit desligado (exato, sem float!)
        for (int j = i + 1; j < total; j++) {
            if (!((mask >> j) & 1)) {
                int nxt = mask | (1 << i) | (1 << j);
                dp[nxt] = max(dp[nxt], dp[mask] + pair_score[i][j]);
            }
        }
    }
    return dp[full];
}

// ============================================================================
// 4B. PAIRING DE 2N ELEMENTOS COM INDICE DE RODADA/TABULEIRO K - O(N^2 * 2^(2N))
// ============================================================================
// Ideia: Quando o ganho depende de qual tabuleiro K (1..N) o par ocupa, a ordem
//        importa, mas K = 1 + popcount(mask) / 2 nao precisa entrar no estado!
ll max_pairing_ordered(const vector<ll>& a) {
    int total = a.size(); // total = 2 * N
    int full = (1 << total) - 1;
    vector<ll> dp(1 << total, -INF);
    dp[0] = 0;

    for (int mask = 0; mask < full; mask++) {
        if (dp[mask] == -INF) continue;
        int level = 1 + (__builtin_popcount(mask) / 2);
        for (int i = 0; i < total; i++) {
            if ((mask >> i) & 1) continue;
            for (int j = i + 1; j < total; j++) {
                if (!((mask >> j) & 1)) {
                    ll gain = 1LL * level * abs(a[i] - a[j]) * std::gcd(a[i], a[j]);
                    int nxt = mask | (1 << i) | (1 << j);
                    dp[nxt] = max(dp[nxt], dp[mask] + gain);
                }
            }
        }
    }
    return dp[full];
}

// ============================================================================
// 5. GROUPING / PARTICIONAMENTO EM SUBMASCARAS - O(3^N)
// ============================================================================
// Ideia: Particiona N elementos em grupos de tamanhos livres maximizando a soma
//        dos scores internos dos grupos.
//        1) Pre-calcula group_val[mask] em O(N * 2^N) isolando o MSB.
//        2) DP iterativa sobre submascaras em O(3^N) (fixando pivot = mask & -mask
//           para cortar simetria e rodar 2x mais rapido; seguro p/ pesos negativos!).
ll max_grouping(const vector<vector<ll>>& happy) {
    int n = happy.size();
    vector<ll> group_val(1 << n, 0);

    for (int mask = 1; mask < (1 << n); mask++) {
        int msb = 31 - __builtin_clz(mask);
        ll sum = group_val[mask ^ (1 << msb)];
        for (int i = 0; i < msb; i++) {
            if ((mask >> i) & 1) sum += happy[msb][i];
        }
        group_val[mask] = sum;
    }

    vector<ll> dp(1 << n, -INF);
    dp[0] = 0;

    for (int mask = 1; mask < (1 << n); mask++) {
        int pivot = mask & -mask; // Obriga o grupo atual a conter o menor elemento livre
        for (int sub = mask; sub; sub = (sub - 1) & mask) {
            if (sub & pivot) {
                dp[mask] = max(dp[mask], group_val[sub] + dp[mask ^ sub]);
            }
        }
    }
    return dp[(1 << n) - 1];
}

} // namespace BitmaskDP
