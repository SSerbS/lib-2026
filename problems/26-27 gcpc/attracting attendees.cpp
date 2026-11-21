#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, c;
    cin >> n >> m >> c;

    vector<vector<int>> person_bands(m), band_fans(n + 1);
    vector<int> rem_bands(m), need_bands(m), fan_cnt(n + 1, 0);

    for (int i = 0; i < m; i++) {
        int k;
        cin >> k;
        rem_bands[i] = k;
        need_bands[i] = (k + 1) / 2;
        person_bands[i].resize(k);
        for (int j = 0; j < k; j++) {
            int b;
            cin >> b;
            person_bands[i][j] = b;
            band_fans[b].push_back(i);
            fan_cnt[b]++;
        }
    }

    vector<bool> band_dead(n + 1, false), person_dead(m, false);
    queue<int> q;
    for (int b = 1; b <= n; b++) {
        if (fan_cnt[b] < c) {
            band_dead[b] = true;
            q.push(b);
        }
    }

    while (!q.empty()) {
        int b = q.front();
        q.pop();
        for (int p : band_fans[b]) {
            if (person_dead[p]) continue;
            rem_bands[p]--;
            if (rem_bands[p] < need_bands[p]) {
                person_dead[p] = true;
                for (int nb : person_bands[p]) {
                    if (band_dead[nb]) continue;
                    fan_cnt[nb]--;
                    if (fan_cnt[nb] < c) {
                        band_dead[nb] = true;
                        q.push(nb);
                    }
                }
            }
        }
    }

    vector<int> ans;
    for (int b = 1; b <= n; b++) {
        if (!band_dead[b]) ans.push_back(b);
    }

    if (ans.empty()) {
        cout << "impossible\n";
    } else {
        cout << "possible\n" << ans.size() << "\n";
        for (int i = 0; i < (int)ans.size(); i++) {
            cout << ans[i] << (i + 1 == (int)ans.size() ? '\n' : ' ');
        }
    }
    return 0;
}
