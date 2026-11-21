#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    unordered_map<int, vector<long long>> by_city;
    by_city.reserve(2 * n);

    long long base_sum = 0;
    for (int i = 0; i < 2 * n; i++) {
        long long d, a;
        int c;
        cin >> d >> a >> c;
        base_sum += a;
        by_city[c].push_back(d - a);
    }

    vector<long long> gains;
    gains.reserve(2 * n);
    for (auto& [c, vec] : by_city) {
        sort(vec.rbegin(), vec.rend());
        int m = (int)vec.size();
        for (int j = 0; j < m; j++) {
            if (j < m / 2) gains.push_back(vec[j] + c);
            else if (m % 2 == 1 && j == m / 2) gains.push_back(vec[j]);
            else gains.push_back(vec[j] - c);
        }
    }

    nth_element(gains.begin(), gains.begin() + n, gains.end(), greater<long long>());
    long long ans = base_sum;
    for (int i = 0; i < n; i++) ans += gains[i];

    cout << ans << "\n";
    return 0;
}
