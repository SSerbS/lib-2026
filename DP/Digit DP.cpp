#include <bits/stdc++.h>
using namespace std;

using ll = long long;

/*
================================================================================
                         GUIA RAPIDO DE DIGIT DP
================================================================================
Estados padrao: dfs(pos, custom_state, tight, started)
- pos:     digito atual da esquerda p/ direita (0 .. s.size() - 1).
- tight:   true se o prefixo escolhido ate aqui e IGUAL ao prefixo do limite 's'
           (restringe o proximo digito a [0 .. s[pos] - '0']; senao vai ate 9).
- started: false enquanto estivermos colocando apenas zeros a esquerda!
           Essencial quando o digito '0' afeta a propriedade (ex: sem digitos
           adjacentes iguais, produto de digitos, contar quantos zeros tem, etc.).

Como responder no intervalo [L, R]:
- Se L, R cabem em long long (<= 10^18):
    ans = solve(R) - (L > 0 ? solve(L - 1) : 0);
- Se L, R sao strings gigantes (ex: 10^1000 dígitos, resposta % MOD):
    ans = (solve(R) - solve(L) + is_valid(L) + MOD) % MOD; // Evita subtrair 1 na string!
================================================================================
*/

// ============================================================================
// MODELO 1: [L, R] EM LONG LONG (Ex: contar numeros sem digitos adjacentes iguais)
// ============================================================================
// Complexidade: O(19 * 11 * 2 * 2 * 10) ~ 8.000 operacoes por consulta.
ll count_no_adj_equal_upto(ll X) {
    if (X < 0) return 0;
    string s = to_string(X);
    int n = s.size();

    // dp[pos][last_digit (0..9, ou 10 = nenhum)][tight][started]
    ll dp[20][11][2][2];
    memset(dp, -1, sizeof(dp));

    auto dfs = [&](auto& self, int pos, int last, bool tight, bool started) -> ll {
        if (pos == n) return 1; // Nota: conta o proprio 0 (started == false no fim)
        ll& res = dp[pos][last][tight][started];
        if (res != -1) return res;

        res = 0;
        int lim = tight ? (s[pos] - '0') : 9;

        for (int d = 0; d <= lim; d++) {
            bool nxt_tight = tight && (d == lim);
            bool nxt_started = started || (d != 0);

            // Se ainda estamos nos zeros a esquerda (!nxt_started), '0' nao conta como digito real!
            if (nxt_started && d == last) continue;

            int nxt_last = nxt_started ? d : 10;
            res += self(self, pos + 1, nxt_last, nxt_tight, nxt_started);
        }
        return res;
    };

    return dfs(dfs, 0, 10, true, false);
}

ll query_range_ll(ll L, ll R) {
    return count_no_adj_equal_upto(R) - (L > 0 ? count_no_adj_equal_upto(L - 1) : 0);
}

// ============================================================================
// MODELO 2: [L, R] EM STRING GIGANTE % MOD (Ex: soma dos digitos multipla de D)
// ============================================================================
// Complexidade: O(|S| * D * 10) tempo e O(|S| * D * 2) espaco.
const ll MOD = 1e9 + 7;

ll solve_upto_str(const string& s, int D) {
    int n = s.size();
    // Como '0' a esquerda nao altera a soma % D, aqui nem precisamos de 'started'!
    vector<array<ll, 2>> dp(n * D, {-1, -1});

    auto dfs = [&](auto& self, int pos, int rem, bool tight) -> ll {
        if (pos == n) return (rem == 0 ? 1 : 0); // Inclui o numero 0 (rem == 0)
        ll& res = dp[pos * D + rem][tight];
        if (res != -1) return res;

        res = 0;
        int lim = tight ? (s[pos] - '0') : 9;
        for (int d = 0; d <= lim; d++) {
            res += self(self, pos + 1, (rem + d) % D, tight && (d == lim));
            if (res >= MOD) res -= MOD;
        }
        return res;
    };

    return dfs(dfs, 0, 0, true);
}

ll query_range_str(const string& L, const string& R, int D) {
    auto is_valid = [&](const string& s) {
        int rem = 0;
        for (char c : s) rem = (rem + (c - '0')) % D;
        return rem == 0 ? 1LL : 0LL;
    };
    ll ans = (solve_upto_str(R, D) - solve_upto_str(L, D) + is_valid(L)) % MOD;
    if (ans < 0) ans += MOD;
    return ans;
}
