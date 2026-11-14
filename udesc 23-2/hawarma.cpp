#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    if (!(cin >> n)) return 0;

    cout << 3 << "\n";
    cout << -5 * n << " " << 0 << " " << 2 * n << "\n";

    return 0;
}
