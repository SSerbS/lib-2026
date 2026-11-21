#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;
    vector<int> C(N), S(N);
    for (int i = 0; i < N; i++) cin >> C[i] >> S[i];

    vector<int> next_diff(N, -1);
    for (int i = N - 2; i >= 0; i--) {
        next_diff[i] = (S[i] != S[i + 1]) ? (i + 1) : next_diff[i + 1];
    }

    while (Q--) {
        int D, O;
        cin >> D >> O;
        int L = lower_bound(C.begin(), C.end(), D, greater<int>()) - C.begin();
        if (L == N) {
            cout << -1 << '\n';
        } else if (S[L] != O) {
            cout << L + 1 << '\n';
        } else {
            cout << (next_diff[L] == -1 ? -1 : next_diff[L] + 1) << '\n';
        }
    }
    return 0;
}
