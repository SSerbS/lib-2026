#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<long long> v(n + 1);
    vector<vector<int>> packs(n + 1);

    for (int i = 1; i <= n; ++i) {
        int k;
        cin >> k >> v[i];
        packs[i].resize(k);
        for (int j = 0; j < k; ++j) {
            cin >> packs[i][j];
        }
    }

    vector<int> freq(m + 1, 0);
    int distinct = 0;
    long long current_cost = 0;
    long long min_cost = -1;
    int best_l = -1, best_r = -1;

    int l = 1;
    for (int r = 1; r <= n; ++r) {
        current_cost += v[r];
        for (int sticker : packs[r]) {
            if (freq[sticker] == 0) distinct++;
            freq[sticker]++;
        }

        while (distinct == m) {
            if (min_cost == -1 || current_cost < min_cost) {
                min_cost = current_cost;
                best_l = l;
                best_r = r;
            }
            current_cost -= v[l];
            for (int sticker : packs[l]) {
                freq[sticker]--;
                if (freq[sticker] == 0) distinct--;
            }
            l++;
        }
    }

    if (min_cost == -1) {
        cout << -1 << "\n";
    } else {
        cout << min_cost << "\n";
        cout << best_l << " " << best_r << "\n";
    }

    return 0;
}
