#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& v : a) cin >> v;

    long long total = 1LL * n * (n + 1) / 2;
    long long bad = 0;
    vector<int> pref(n + 1);
    vector<int> cnt(2 * n + 1);

    for (int x = 1; x <= 9; x++) {
        fill(cnt.begin(), cnt.end(), 0);
        pref[0] = n; // offset de +n para evitar índices negativos
        int pending_idx = 0;

        for (int i = 1; i <= n; i++) {
            pref[i] = pref[i - 1] + (a[i - 1] <= x ? -1 : 1);
            if (a[i - 1] == x) {
                while (pending_idx < i) {
                    cnt[pref[pending_idx]]++;
                    pending_idx++;
                }
            }
            bad += cnt[pref[i]];
        }
    }

    cout << total - bad << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
