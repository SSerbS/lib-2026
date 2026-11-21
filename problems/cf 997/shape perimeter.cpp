#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    int perim = 4 * m;
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        if (i > 0) perim += 2 * (x + y);
    }
    cout << perim << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
