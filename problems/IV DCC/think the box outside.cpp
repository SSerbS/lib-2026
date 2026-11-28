#include <bits/stdc++.h>
using namespace std;

bool fits(int h1, int w1, int h2, int w2, int H, int W) {
    return (h1 + h2 <= H && max(w1, w2) <= W) ||
           (max(h1, h2) <= H && w1 + w2 <= W);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int a1, l1, a2, l2, a3, l3, a4, l4, ap, lp;
    cin >> a1 >> l1 >> a2 >> l2 >> a3 >> l3 >> a4 >> l4 >> ap >> lp;
    bool ok = fits(a2, l2, a3, l3, a1, l1) && fits(a1, l1, a4, l4, ap, lp);
    cout << (ok ? "SIM\n" : "NAO\n");
}
