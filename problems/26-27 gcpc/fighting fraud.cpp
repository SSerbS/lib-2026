#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    unordered_map<string, int> state;
    state.reserve(n * 2);

    for (int i = 0; i < n; i++) {
        string op, item;
        cin >> op >> item;
        int& st = state[item];
        if (op == "pickup") {
            if (st != 0) { cout << "no\n"; return 0; }
            st = 1;
        } else {
            if (st != 1) { cout << "no\n"; return 0; }
            st = 2;
        }
    }

    for (auto& [k, v] : state) {
        if (v != 2) { cout << "no\n"; return 0; }
    }
    cout << "yes\n";
    return 0;
}
