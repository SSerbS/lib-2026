#include <bits/stdc++.h>
using namespace std;

static constexpr int MOD = 998244353;
static constexpr int MAXF = 400005;

long long fact[MAXF], inv_fact[MAXF];

long long power(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

void init() {
    fact[0] = 1;
    for (int i = 1; i < MAXF; i++) fact[i] = fact[i - 1] * i % MOD;
    inv_fact[MAXF - 1] = power(fact[MAXF - 1], MOD - 2);
    for (int i = MAXF - 1; i > 0; i--) inv_fact[i - 1] = inv_fact[i] * i % MOD;
}

long long catalan(int k) {
    if (k <= 1) return 1;
    long long num = fact[2 * k];
    long long den = inv_fact[k] * inv_fact[k + 1] % MOD;
    return num * den % MOD;
}

void solve() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> segs;
    segs.reserve(n + m + 1);
    for (int i = 0; i < m; i++) {
        int l, r;
        cin >> l >> r;
        segs.push_back({l, r});
    }
    segs.push_back({1, n});
    for (int i = 1; i <= n; i++) segs.push_back({i, i});

    sort(segs.begin(), segs.end(), [](const auto& a, const auto& b) {
        if (a.first != b.first) return a.first < b.first;
        return a.second > b.second;
    });
    segs.erase(unique(segs.begin(), segs.end()), segs.end());

    int sz = (int)segs.size();
    vector<int> children(sz, 0);
    vector<int> st;
    st.reserve(sz);

    for (int i = 0; i < sz; i++) {
        while (!st.empty() && segs[st.back()].second < segs[i].first) {
            st.pop_back();
        }
        if (!st.empty()) children[st.back()]++;
        st.push_back(i);
    }

    long long ans = 1;
    for (int i = 0; i < sz; i++) {
        if (children[i] >= 2) {
            ans = ans * catalan(children[i] - 1) % MOD;
        }
    }
    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init();

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
