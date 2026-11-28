#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> l(n), r(n);
    for (int i = 0; i < n; i++) cin >> l[i] >> r[i];

    vector<int> prefMin(m + 1, 1e9), prefMax(m + 1, -1e9);
    for (int j = 1; j <= m; j++) {
        int a, b;
        cin >> a >> b;
        prefMin[j] = min(prefMin[j - 1], a);
        prefMax[j] = max(prefMax[j - 1], b);
    }

    for (int i = 0; i < n; i++) {
        int lo = 1, hi = m, ans = -1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (prefMin[mid] < l[i] || prefMax[mid] > r[i]) {
                ans = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        cout << ans << '\n';
    }
}
