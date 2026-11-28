#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    string s;
    cin >> n >> s;
    int cntD = count(s.begin(), s.end(), 'D');
    int q = n / 5, rem = n % 5;

    int r = -1;
    if (cntD == q) r = rem;
    else if (cntD == q + 1 && rem > 0) r = 0;

    if (r == -1) {
        cout << -1 << '\n';
        return;
    }
    string ans(n, 'C');
    for (int i = r; i < n; i += 5) ans[i] = 'D';
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
