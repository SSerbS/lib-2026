#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    uint64_t basis[60]{};
    int rank = 0;

    for (int i = 0; i < n; i++) {
        uint64_t x;
        cin >> x;
        for (int b = 59; b >= 0; b--) {
            if (!((x >> b) & 1)) continue;
            if (!basis[b]) {
                basis[b] = x;
                rank++;
                break;
            }
            x ^= basis[b];
        }
    }

    cout << (1ULL << rank) << "\n";
    return 0;
}
