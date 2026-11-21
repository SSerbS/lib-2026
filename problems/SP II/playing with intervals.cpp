#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long K;
    cin >> N >> K;

    vector<vector<int>> cols(2 * K + 1);
    vector<int> relevant;
    relevant.reserve(3 * N);

    for (int i = 0; i < N; i++) {
        int x, y;
        cin >> x >> y;
        int s = x + y, d = y - x;
        cols[s].push_back(d);
        for (int ns : {s - 2, s, s + 2}) {
            if (ns >= 2 && ns <= 2 * K - 2) relevant.push_back(ns);
        }
    }

    sort(relevant.begin(), relevant.end());
    relevant.erase(unique(relevant.begin(), relevant.end()), relevant.end());

    for (int s : relevant) {
        for (int ns : {s - 2, s, s + 2}) {
            if (ns >= 0 && ns <= 2 * K && !cols[ns].empty()) {
                sort(cols[ns].begin(), cols[ns].end());
            }
        }
    }

    long long total_score = 0;
    for (int s : relevant) {
        long long d_max = min((long long)s, 2 * K - s);
        long long limit = d_max - 2; // avaliamos M(., u) para u = d - 2 <= d_max - 2
        if (limit < 1) continue;

        vector<pair<int, int>> ev; // (d_val, type: 0=s, 1=s-2, 2=s+2)
        auto add_ev = [&](int col_idx, int type) {
            if (col_idx < 0 || col_idx > 2 * K) return;
            for (int d : cols[col_idx]) {
                if (d <= limit) ev.push_back({d, type});
            }
        };
        add_ev(s, 0);
        add_ev(s - 2, 1);
        add_ev(s + 2, 2);
        if (ev.empty()) continue;

        sort(ev.begin(), ev.end());
        long long m_cur = 0, m_left = 0, m_right = 0;
        int idx = 0, sz = (int)ev.size();
        while (idx < sz) {
            int cur_d = ev[idx].first;
            while (idx < sz && ev[idx].first == cur_d) {
                int type = ev[idx].second;
                if (type == 0) m_cur = max(m_cur, (long long)cur_d);
                else if (type == 1) m_left = max(m_left, (long long)cur_d);
                else m_right = max(m_right, (long long)cur_d);
                idx++;
            }
            long long next_d = (idx < sz) ? ev[idx].first : (limit + 2);
            long long val = max(m_cur, min(m_left, m_right));
            long long cnt = (next_d - cur_d) / 2;
            total_score += val * cnt;
        }
    }

    long long total_intervals = K * (K + 1) / 2;
    long long g = gcd(total_score, total_intervals);
    cout << total_score / g << ' ' << total_intervals / g << '\n';
    return 0;
}
