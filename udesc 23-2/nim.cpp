#include <iostream>
#include <numeric>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a, b, k;
    if (!(cin >> a >> b >> k)) return 0;

    if (std::gcd(a, b) <= k) {
        cout << "S\n";
    } else {
        cout << "N\n";
    }

    return 0;
}
