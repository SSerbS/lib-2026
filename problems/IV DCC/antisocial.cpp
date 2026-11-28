#include <bits/stdc++.h>
using namespace std;

static constexpr long long MOD = 998244353;
static constexpr long long INV2 = (MOD + 1) / 2;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;

    // Coleta os O(log n) tamanhos alcançáveis
    vector<int> lens;
    auto add_len = [&](int x) {
        if (x > 0) lens.push_back(x);
    };
    add_len(n);
    for (int i = 0; i < (int)lens.size(); i++) {
        int L = lens[i];
        if (L >= 3) {
            int m = L / 2;
            if (L % 2 == 1) add_len(m);
            else { add_len(m - 1); add_len(m); }
        }
        sort(lens.begin(), lens.end());
        lens.erase(unique(lens.begin(), lens.end()), lens.end());
        // reinicia varredura apenas se inseriu algo novo (<= 2*log n iterações)
    }
    // Forma limpa sem re-varrer: BFS com set
    set<int> st = {n};
    queue<int> q;
    q.push(n);
    while (!q.empty()) {
        int L = q.front(); q.pop();
        if (L < 3) continue;
        int a = (L - 1) / 2, b = L / 2;
        for (int nxt : {a, b}) {
            if (nxt > 0 && st.insert(nxt).second) q.push(nxt);
        }
    }
    lens.assign(st.begin(), st.end());
    int K = lens.size();
    auto idx_of = [&](int L) {
        return (int)(lower_bound(lens.begin(), lens.end(), L) - lens.begin());
    };

    // Contagem de intervalos de cada tamanho
    vector<long long> cnt(K, 0);
    cnt[idx_of(n)] = 1;
    for (int i = K - 1; i >= 0; i--) {
        int L = lens[i];
        if (L < 3) continue;
        if (L % 2 == 1) {
            cnt[idx_of(L / 2)] += 2 * cnt[i];
        } else {
            cnt[idx_of(L / 2 - 1)] += cnt[i];
            cnt[idx_of(L / 2)] += cnt[i];
        }
    }

    // Fatoriais
    vector<long long> fact(n + 1, 1);
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;

    long long mult = 1;
    long long even_splits = 0;
    map<int, long long> phase_cnt;
    for (int i = 0; i < K; i++) {
        int L = lens[i];
        if (L >= 3) {
            phase_cnt[(L + 1) / 2] += cnt[i];
            if (L % 2 == 0) even_splits += cnt[i];
        }
    }
    for (auto &[D, c] : phase_cnt) mult = mult * fact[c] % MOD;
    mult = mult * modpow(2, even_splits) % MOD;

    long long S = 0;
    if (st.count(1)) S += cnt[idx_of(1)];
    if (st.count(2)) S += 2 * cnt[idx_of(2)];
    mult = mult * fact[S - 1] % MOD;

    // DP de probabilidade de sobrevivência até D = 1
    vector<vector<int>> dp(K);
    for (int i = 0; i < K; i++) {
        int L = lens[i];
        dp[i].assign(L, 0);
        if (L <= 2) {
            fill(dp[i].begin(), dp[i].end(), 1);
        } else if (L % 2 == 1) {
            int m = L / 2;
            const auto &sub = dp[idx_of(m)];
            for (int j = 0; j < m; j++) {
                dp[i][j] = sub[j];
                dp[i][m + 1 + j] = sub[j];
            }
        } else {
            int m = L / 2;
            const auto &sub1 = dp[idx_of(m - 1)];
            const auto &sub2 = dp[idx_of(m)];
            // Escolha 1: assento m-1 morre -> [0..m-2] (tam m-1) e [m..2m-1] (tam m)
            for (int j = 0; j < m - 1; j++) dp[i][j] = (dp[i][j] + sub1[j] * INV2) % MOD;
            for (int j = 0; j < m; j++) dp[i][m + j] = (dp[i][m + j] + sub2[j] * INV2) % MOD;
            // Escolha 2: assento m morre -> [0..m-1] (tam m) e [m+1..2m-1] (tam m-1)
            for (int j = 0; j < m; j++) dp[i][j] = (dp[i][j] + sub2[j] * INV2) % MOD;
            for (int j = 0; j < m - 1; j++) dp[i][m + 1 + j] = (dp[i][m + 1 + j] + sub1[j] * INV2) % MOD;
        }
    }

    const auto &res = dp[idx_of(n)];
    for (int i = 0; i < n; i++) {
        cout << (res[i] * mult % MOD) << (i + 1 == n ? '\n' : ' ');
    }
}
