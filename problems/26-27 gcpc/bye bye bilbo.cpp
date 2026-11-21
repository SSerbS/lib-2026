#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> p(n + 1, 0);
    for (int i = 2; i <= n; i++) cin >> p[i];

    vector<int> max_uncov(n + 1, 0);
    vector<int> ans;

    for (int u = n; u >= 1; u--) {
        if (max_uncov[u] == k - 1 || (u == 1 && max_uncov[u] >= 0)) {
            ans.push_back(u);
            max_uncov[u] = -1;
        } else if (max_uncov[u] >= 0) {
            max_uncov[p[u]] = max(max_uncov[p[u]], max_uncov[u] + 1);
        }
    }

    cout << ans.size() << "\n";
    for (int i = 0; i < (int)ans.size(); i++) {
        cout << ans[i] << (i + 1 == (int)ans.size() ? '\n' : ' ');
    }
    return 0;
}
