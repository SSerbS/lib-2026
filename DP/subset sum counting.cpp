// Subset Sum Counting (0/1 Knapsack)
// Complexidade: O(N * min(max_sum, soma_total)) em tempo | O(max_sum) em espaço
// Retorna dp[s] = número de subconjuntos de `a` com soma exata `s` (mod MOD)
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
