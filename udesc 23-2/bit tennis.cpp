#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    string s;
    if (!(cin >> n >> k >> s)) return 0;

    int rem = 0;
    for (char c : s) {
        rem = (rem * 2 + (c - '0')) % 3;
    }

    if (n % 2 == 0 && rem != 0) {
        cout << "GIOVANA\n";
    } else {
        cout << "JULIA\n";
    }

    return 0;
}
