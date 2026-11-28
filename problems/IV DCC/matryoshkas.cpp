#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> c(n + 1, 0);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        c[x]++;
    }
    int limit = n, ans = 0;
    for (int j = 1; j <= n; j++) {
        limit = min(limit, c[j] + j - 1);
        if (limit >= j) ans = j;
        else break;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
