#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    if (k < n - 1 || 2 * k > 3 * (n - 1)) {
        cout << -1 << '\n';
        return 0;
    }
    int w = k - (n - 1);
    for (int d = 1; d <= w; d++) {
        for (int i = 0; i < n; i++) {
            cout << (i + 1) << " > " << ((i + d) % n + 1) << '\n';
        }
    }
    for (int d = w + 1; d <= n / 2; d++) {
        int lim = (2 * d == n) ? n / 2 : n;
        for (int i = 0; i < lim; i++) {
            cout << (i + 1) << " = " << ((i + d) % n + 1) << '\n';
        }
    }
}
