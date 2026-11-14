#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    if (n >= 23) {
        cout << "S\n";
        return 0;
    }

    int max_sum = 0;
    for (int x : a) max_sum += x;

    vector<char> seen(max_sum + 1, 0);
    seen[0] = 1;
    int cur_max = 0;

    for (int x : a) {
        for (int s = cur_max; s >= 0; --s) {
            if (seen[s]) {
                if (seen[s + x]) {
                    cout << "S\n";
                    return 0;
                }
                seen[s + x] = 1;
            }
        }
        cur_max += x;
    }

    cout << "N\n";

    return 0;
}
