#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, k;
    string s;
    cin >> n >> k >> s;

    long long c0 = count(s.begin(), s.end(), '0');
    long long c1 = n - c0;

    long long M = min<long long>(n, max(c0, c1) + k);
    long long m = n - M;

    long long ans = 1 + M * (M + 1) / 2 + m * (m + 1) / 2;
    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
