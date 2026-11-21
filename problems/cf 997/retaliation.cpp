#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    long long num = 2 * a[1] - a[2];
    if (num < 0 || num % (n + 1) != 0) {
        cout << "NO\n";
        return;
    }

    long long y = num / (n + 1);
    long long x = a[1] - n * y;
    if (x < 0) {
        cout << "NO\n";
        return;
    }

    for (int i = 1; i <= n; i++) {
        if (a[i] != x * i + y * (n - i + 1)) {
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
