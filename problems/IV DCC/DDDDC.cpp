#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    while (q--) {
        string s, t;
        cin >> s >> t;
        int j = 0;
        for (char c : s) {
            if (j < (int)t.size() && c == t[j]) j++;
        }
        cout << (j == (int)t.size() ? "SIM\n" : "NAO\n");
    }
}
