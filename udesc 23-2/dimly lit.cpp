#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<int> p(m);
    for (int i = 0; i < m; ++i) {
        cin >> p[i];
    }

    int ans = max(p[0], n - p[m - 1]);
    for (int i = 0; i + 1 < m; ++i) {
        ans = max(ans, (p[i + 1] - p[i] + 1) / 2);
    }

    cout << ans << "\n";

    return 0;
}
