#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<long long> B(N + 2);
    for (int i = 0; i < N + 2; i++) cin >> B[i];

    sort(B.begin(), B.end());
    long long S = B.back();

    __int128 sum_rest = 0;
    for (int i = 0; i < N + 1; i++) sum_rest += B[i];
    long long M = (long long)(sum_rest - (__int128)(N - 1) * S);

    vector<long long> A;
    A.reserve(N);
    bool removed_M = false;
    for (int i = 0; i < N + 1; i++) {
        if (!removed_M && B[i] == M) {
            removed_M = true;
            continue;
        }
        A.push_back(S - B[i]);
    }
    sort(A.begin(), A.end());

    cout << S << ' ' << M << '\n';
    for (int i = 0; i < N; i++) {
        cout << A[i] << (i + 1 == N ? '\n' : ' ');
    }
    return 0;
}
