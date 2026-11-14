#include <iostream>
#include <vector>
#include <string>
#include <numeric>

using namespace std;

const long long MOD = 1e9 + 7;

long long power(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

long long modInverse(long long n) {
    return power(n, MOD - 2);
}

struct State {
    int mask;
    vector<int> seq;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    string d;
    if (!(cin >> n >> m >> d)) return 0;

    vector<State> states;
    vector<int> full_perm_ids;

    auto gen = [&](auto& self, int mask, vector<int>& cur) -> int {
        int id = states.size();
        states.push_back({mask, cur});
        if ((int)cur.size() == n) {
            full_perm_ids.push_back(id);
        }
        return id;
    };

    // Gerar estados por tamanho crescente para indexar transições facilmente
    vector<vector<int>> by_len(n + 1);
    states.push_back({0, {}});
    by_len[0].push_back(0);

    vector<vector<int>> next_state(14000, vector<int>(n, -1));

    for (int len = 0; len < n; ++len) {
        for (int u : by_len[len]) {
            for (int p = 0; p < n; ++p) {
                if (!(states[u].mask & (1 << p))) {
                    vector<int> nxt_seq = states[u].seq;
                    nxt_seq.push_back(p);
                    int v = states.size();
                    states.push_back({states[u].mask | (1 << p), nxt_seq});
                    by_len[len + 1].push_back(v);
                    next_state[u][p] = v;
                }
            }
        }
    }

    vector<vector<pair<int, int>>> transitions(n);
    for (int p = 0; p < n; ++p) {
        for (int len = n - 1; len >= 0; --len) {
            for (int u : by_len[len]) {
                if (!(states[u].mask & (1 << p))) {
                    transitions[p].push_back({u, next_state[u][p]});
                }
            }
        }
    }

    vector<long long> dp(states.size(), 0);
    dp[0] = 1;

    vector<long long> count_faces(n, 0);
    for (int i = m - 1; i >= 0; --i) {
        int p = d[i] - 'a';
        count_faces[p]++;
        for (auto [u, v] : transitions[p]) {
            dp[v] += dp[u];
        }
    }

    long long total_outcomes_mod = 1;
    for (int p = 0; p < n; ++p) {
        total_outcomes_mod = (total_outcomes_mod * (count_faces[p] % MOD)) % MOD;
    }
    long long inv_total = modInverse(total_outcomes_mod);

    vector<vector<long long>> pos_ways(n, vector<long long>(n, 0));
    bool perm_fair = true;
    long long first_perm_ways = dp[by_len[n][0]];
    long long prod_prob = 1;

    for (int id : by_len[n]) {
        long long w = dp[id];
        if (w != first_perm_ways) perm_fair = false;

        long long prob = (w % MOD) * inv_total % MOD;
        prod_prob = (prod_prob * prob) % MOD;

        for (int pos = 0; pos < n; ++pos) {
            int player = states[id].seq[pos];
            pos_ways[player][pos] = (pos_ways[player][pos] + w) % MOD;
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            long long ans = (pos_ways[i][j] * inv_total) % MOD;
            cout << ans << (j + 1 == n ? "" : " ");
        }
        cout << "\n";
    }

    cout << (perm_fair ? "S\n" : "N\n");
    cout << prod_prob << "\n";

    return 0;
}
