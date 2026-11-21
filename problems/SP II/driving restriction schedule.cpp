#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    long long t = 0;
    for (int i = 0; i < N; i++) {
        long long x;
        cin >> x;
        t += x;
    }
    if (t > 120) t += 180;
    if (t > 720) t += 180;
    cout << t << '\n';
    return 0;
}
