#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    if (!(cin >> n >> s)) return 0;

    if (n % 2 != 0) {
        cout << 0 << "\n";
        return 0;
    }

    vector<int> dp(n + 1, 0), next_dp(n + 1, 0);
    dp[0] = 1;

    for (int i = 0; i < n; ++i) {
        int limit = min(i + 1, n - i);
        fill(next_dp.begin(), next_dp.begin() + limit + 1, 0);

        for (int b = 0; b <= i && b <= n - i; ++b) {
            if (!dp[b]) continue;
            if (s[i] == '(' || s[i] == '?') {
                if (b + 1 <= limit) {
                    next_dp[b + 1] = (next_dp[b + 1] + dp[b]) % MOD;
                }
            }
            if (s[i] == ')' || s[i] == '?') {
                if (b - 1 >= 0) {
                    next_dp[b - 1] = (next_dp[b - 1] + dp[b]) % MOD;
                }
            }
        }
        dp = next_dp;
    }

    cout << dp[0] << "\n";

    return 0;
}
