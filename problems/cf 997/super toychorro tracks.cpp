#include <bits/stdc++.h>
using namespace std;

string repeat_str(const string& pat, int times) {
    string res;
    res.reserve(pat.size() * max(0, times));
    for (int i = 0; i < times; i++) res += pat;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int s, c;
    if (!(cin >> s >> c)) return 0;

    int sp = s - (s % 2);
    int cp = c - (c % 2);

    if (sp == 0) {
        if (cp < 12) {
            cout << "LLLL\n";
        } else {
            int cpp = cp - (cp % 4);
            int k = (cpp - 4) / 4; // k >= 2
            string ans = "L" + repeat_str("RL", k - 1) + "LL" + repeat_str("RL", k - 1) + "L";
            cout << ans << "\n";
        }
        return 0;
    }

    if (cp == 4) {
        int m = sp / 2;
        string side(m, 'S');
        cout << side << "LL" << side << "LL\n";
    } else if (cp == 8) {
        int m = (sp - 2) / 2;
        string pad(m, 'S');
        cout << pad << "LL" << pad << "RLLRLLSS\n";
    } else if (cp % 4 == 0) { // cp >= 12
        int k = (cp - 4) / 4;
        int m = sp / 2;
        string pad(m, 'S');
        string ans = "L" + repeat_str("RL", k - 1) + pad + "LL" + pad + repeat_str("RL", k - 1) + "L";
        cout << ans << "\n";
    } else if (cp == 6) {
        int m = (sp - 2) / 2;
        string ans = "LSL" + string(m, 'S') + "LRLL" + string(m + 1, 'S');
        cout << ans << "\n";
    } else { // cp % 4 == 2 e cp >= 10
        int k = (cp - 6) / 4; // k >= 1
        int m = (sp - 2) / 2;
        string pad(m, 'S');
        string ans = "L" + repeat_str("RL", k - 1) + "R" + pad + "LSL" + pad + repeat_str("LR", k) + "LLS";
        cout << ans << "\n";
    }

    return 0;
}
