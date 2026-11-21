#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    string ans(k, 'a');
    const string pat = "bcd";
    for (int i = 0; i < n - k; i++) ans.push_back(pat[i % 3]);
    cout << ans << "\n";
    return 0;
}
