#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    if (!(cin >> n >> s)) return 0;

    string ans = "";
    int i = 0;
    while (i < n) {
        if (i + 1 >= n || s[i] != 'a' || s[i + 1] != 'b') {
            cout << ":(\n";
            return 0;
        }
        if (i + 2 < n && s[i + 2] == 'a' && (i + 3 == n || s[i + 3] == 'a')) {
            ans += '1';
            i += 3;
        } else {
            ans += '0';
            i += 2;
        }
    }

    cout << ans << "\n";

    return 0;
}
