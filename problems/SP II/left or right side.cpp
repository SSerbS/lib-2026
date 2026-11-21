#include <bits/stdc++.h>
using namespace std;

static short cost_tbl[500][500][500];
static int dp[502][502];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> P(N), pos(N);
    for (int i = 0; i < N; i++) {
        cin >> P[i];
        pos[P[i]] = i;
    }

    vector<int> prv(N), nxt(N), side(N);
    for (int u = 0; u < N; u++) {
        // Monta lista sem o elemento u
        int last = -1, alt = 0;
        for (int i = 0; i < N; i++) {
            if (P[i] == u) continue;
            side[i] = (P[i] < u) ? 0 : 1;
            prv[i] = last;
            nxt[i] = -1;
            if (last != -1) {
                nxt[last] = i;
                alt += (side[last] != side[i]);
            }
            last = i;
        }

        auto remove_val = [&](int val, int& cur_alt) {
            int p = pos[val];
            int l = prv[p], r = nxt[p];
            if (l != -1) cur_alt -= (side[l] != side[p]);
            if (r != -1) cur_alt -= (side[p] != side[r]);
            if (l != -1 && r != -1) cur_alt += (side[l] != side[r]);
            if (l != -1) nxt[l] = r;
            if (r != -1) prv[r] = l;
        };

        auto restore_val = [&](int val, int& cur_alt) {
            int p = pos[val];
            int l = prv[p], r = nxt[p];
            if (l != -1 && r != -1) cur_alt -= (side[l] != side[r]);
            if (l != -1) { nxt[l] = p; cur_alt += (side[l] != side[p]); }
            if (r != -1) { prv[r] = p; cur_alt += (side[p] != side[r]); }
        };

        for (int L = 0; L <= u; L++) {
            int cur_alt = alt;
            cost_tbl[L][N - 1][u] = (short)cur_alt;
            for (int R = N - 1; R > u; R--) {
                remove_val(R, cur_alt);
                cost_tbl[L][R - 1][u] = (short)cur_alt;
            }
            for (int R = u + 1; R < N; R++) {
                restore_val(R, cur_alt);
            }
            if (L < u) remove_val(L, alt);
        }
    }

    for (int len = 1; len <= N; len++) {
        for (int L = 0; L + len - 1 < N; L++) {
            int R = L + len - 1;
            int best = 0;
            for (int u = L; u <= R; u++) {
                int left_dp = (u > L) ? dp[L][u - 1] : 0;
                int right_dp = (u < R) ? dp[u + 1][R] : 0;
                best = max(best, left_dp + right_dp + (int)cost_tbl[L][R][u]);
            }
            dp[L][R] = best;
        }
    }

    cout << dp[0][N - 1] << '\n';
    return 0;
}
