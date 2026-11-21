#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    long long p, q;
    cin >> s >> t >> p >> q;

    if (p == 0 || q == 0) {
        cout << "=\n";
        return 0;
    }

    string a = s + t, b = t + s;
    if (a == b) cout << "=\n";
    else if (a < b) cout << "<\n";
    else cout << ">\n";
    return 0;
}
