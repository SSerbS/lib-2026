#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<long long, long long>> A(n), B(n);
    long long sAx = 0, sAy = 0, sBx = 0, sBy = 0;

    for (int i = 0; i < n; i++) {
        cin >> A[i].first >> A[i].second;
        sAx += A[i].first;
        sAy += A[i].second;
    }
    for (int i = 0; i < n; i++) {
        cin >> B[i].first >> B[i].second;
        sBx += B[i].first;
        sBy += B[i].second;
    }

    long long vx = sBx - sAx;
    long long vy = sBy - sAy;
    if (vx == 0 && vy == 0) {
        cout << "impossible\n";
        return 0;
    }

    i128 C = (i128)vx * (sAx + sBx) + (i128)vy * (sAy + sBy);
    i128 denom = (i128)n * ((i128)vx * vx + (i128)vy * vy);

    vector<pair<long long, long long>> refA;
    refA.reserve(n);

    for (auto [x, y] : A) {
        i128 t = (i128)2 * n * ((i128)vx * x + (i128)vy * y) - C;
        if (t >= 0) {
            cout << "impossible\n";
            return 0;
        }
        i128 numX = t * vx;
        i128 numY = t * vy;
        if (numX % denom != 0 || numY % denom != 0) {
            cout << "impossible\n";
            return 0;
        }
        long long rx = x - (long long)(numX / denom);
        long long ry = y - (long long)(numY / denom);
        refA.push_back({rx, ry});
    }

    for (auto [x, y] : B) {
        i128 t = (i128)2 * n * ((i128)vx * x + (i128)vy * y) - C;
        if (t <= 0) {
            cout << "impossible\n";
            return 0;
        }
    }

    sort(refA.begin(), refA.end());
    sort(B.begin(), B.end());
    cout << (refA == B ? "possible\n" : "impossible\n");
    return 0;
}
