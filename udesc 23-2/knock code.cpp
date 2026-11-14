#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    if (!(cin >> n >> s)) return 0;

    for (int i = 0; i < n; ++i) {
        char c = s[i];
        if (c == 'K') c = 'C';
        int idx = c - 'A';
        if (c > 'K') idx--;

        int row = idx / 5 + 1;
        int col = idx % 5 + 1;

        if (i > 0) cout << ' ';
        cout << string(row, '*') << ' ' << string(col, '*');
    }
    cout << "\n";

    return 0;
}
