#include <iostream>
#include <set>

using namespace std;

bool ok(long long R, long long C, long long r, long long c) {
    if (r < 1 || r >= R || c < 1 || c >= C) return false;
    set<long long> areas = {
        r * c,
        r * (C - c),
        (R - r) * c,
        (R - r) * (C - c)
    };
    return areas.size() == 4;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long R, C;
    cin >> R >> C;

    for (long long c = 1; c <= 2; ++c) {
        if (ok(R, C, 1, c)) {
            cout << 1 << " " << c << "\n";
            return 0;
        }
    }

    cout << "*\n";
    return 0;
}
