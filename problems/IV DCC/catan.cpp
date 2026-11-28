#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long m, t;
    cin >> m >> t;
    if (m < t) swap(m, t);
    cout << t + (m - t) / 5 << '\n';
}
