#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    const string eq[4] = {"Reformer", "Cadillac", "Chair", "Barrel"};
    cout << eq[(n - 1) % 4] << '\n';
}
