#include <bits/stdc++.h>
using namespace std;

int xor_supermasks(int m, int r) {
    int res = 0, pref = 0;
    for (int i = 29; i >= 0; i--) {
        int bit = 1 << i;
        if (m & bit) {
            if (!(r & bit)) {
                int low_mask = bit - 1;
                int free_mask = low_mask & ~r;
                int cnt_free = __builtin_popcount(free_mask);
                if (cnt_free == 0) {
                    res ^= (pref | (r & low_mask));
                } else if (cnt_free == 1) {
                    res ^= free_mask;
                }
            }
            pref |= bit;
        } else {
            if (r & bit) break;
        }
    }
    return res;
}

void solve() {
    int k, m;
    string s;
    cin >> k >> m >> s;

    int b = (int)count(s.begin(), s.end(), '1');
    int limit = min(b, m);
    int ans = 0;

    for (int d = 1; d <= limit; d++) {
        if (((b - d) & ((d - 1) >> 1)) == 0) {
            ans ^= xor_supermasks(m, d - 1);
        }
    }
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
