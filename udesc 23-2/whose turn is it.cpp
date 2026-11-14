#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    if (!(cin >> n >> m)) return 0;

    if ((n / m) % 2 == 0) {
        cout << "MARCEL\n";
    } else {
        cout << "JOAOZAO\n";
    }

    return 0;
}
