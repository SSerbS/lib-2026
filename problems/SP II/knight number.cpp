#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Knight { ll x, y; };

// Conta inteiros x em [L, R] com (x & 1) == parity
inline ll count_x(ll L, ll R, int parity) {
    if (L > R) return 0;
    ll first = L + (((L & 1) ^ parity) ? 1 : 0);
    if (first > R) return 0;
    return (R - first) / 2 + 1;
}

// Soma count_x(L(y), R(y), (p - y) & 1) para y em [ya, yb]
// onde L(y) = L0 + a*(y - ya), R(y) = R0 + b*(y - ya)
ll sum_linear_strip(ll ya, ll yb, ll L0, int a, ll R0, int b, int p) {
    if (ya > yb) return 0;
    ll total = 0;
    for (int rem = 0; rem < 2; rem++) {
        ll y_start = ya + (((ya & 1) ^ rem) ? 1 : 0);
        if (y_start > yb) continue;
        ll m = (yb - y_start) / 2 + 1;
        ll l_s = L0 + a * (y_start - ya);
        ll r_s = R0 + b * (y_start - ya);
        int x_par = (p ^ rem) & 1;
        ll c0 = count_x(l_s, r_s, x_par);
        ll diff = (ll)(b - a); // variacao por passo de 2 em y
        total += m * c0 + diff * (m * (m - 1) / 2);
    }
    return total;
}

// Dado um octogono centrado em (X, Y) com raio r, retorna [L, R] e inclinacoes (a, b) para y
bool oct_interval(const Knight& k, ll r, ll y, ll& L, ll& R) {
    if (r < 0) return false;
    ll dy = llabs(y - k.y);
    if (dy > 2 * r) return false;
    ll dx = min(2 * r, 3 * r - dy);
    L = k.x - dx;
    R = k.x + dx;
    return true;
}

// Conta pontos com dist <= D e y >= y_min (valido para D >= 4)
ll count_le(const vector<Knight>& knights, ll D, ll y_min) {
    int n = (int)knights.size();
    ll ans = 0;
    for (int p = 0; p < 2; p++) {
        vector<ll> rad(n);
        for (int i = 0; i < n; i++) {
            int kpar = (int)((knights[i].x + knights[i].y + D) & 1);
            rad[i] = (kpar == p) ? D : (D - 1);
        }

        // Pontos criticos de y: mudancas de inclinacao e intersecoes de arestas
        vector<ll> ys;
        for (int i = 0; i < n; i++) {
            if (rad[i] < 0) continue;
            ll r = rad[i], ky = knights[i].y;
            for (ll y : {ky - 2 * r, ky - r, ky + r, ky + 2 * r,
                         ky - 2 * r - 1, ky + 2 * r + 1}) {
                ys.push_back(y);
            }
        }
        // Intersecoes entre limites L/R de pares de octogonos
        struct Line { ll y0, y1, x0; int slope; };
        vector<Line> lines;
        for (int i = 0; i < n; i++) {
            ll r = rad[i];
            if (r < 0) continue;
            ll kx = knights[i].x, ky = knights[i].y;
            // L(y) em 3 trechos e R(y) em 3 trechos
            lines.push_back({ky - 2 * r, ky - r, kx - r, -1});
            lines.push_back({ky - r, ky + r, kx - 2 * r, 0});
            lines.push_back({ky + r, ky + 2 * r, kx - 2 * r, 1});
            lines.push_back({ky - 2 * r, ky - r, kx + r, 1});
            lines.push_back({ky - r, ky + r, kx + 2 * r, 0});
            lines.push_back({ky + r, ky + 2 * r, kx + 2 * r, -1});
        }
        int m = (int)lines.size();
        for (int i = 0; i < m; i++) {
            for (int j = i + 1; j < m; j++) {
                if (lines[i].slope == lines[j].slope) continue;
                ll lo = max(lines[i].y0, lines[j].y0);
                ll hi = min(lines[i].y1, lines[j].y1);
                if (lo > hi) continue;
                // x0_i + s_i*(y - y0_i) = x0_j + s_j*(y - y0_j)
                ll num = (lines[j].x0 - lines[j].slope * lines[j].y0) -
                         (lines[i].x0 - lines[i].slope * lines[i].y0);
                ll den = lines[i].slope - lines[j].slope;
                ll y_int = num / den;
                for (ll dy = -1; dy <= 1; dy++) {
                    if (y_int + dy >= lo && y_int + dy <= hi) ys.push_back(y_int + dy);
                }
            }
        }
        ys.push_back(y_min);
        sort(ys.begin(), ys.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());

        auto eval_strip = [&](ll ya, ll yb) -> ll {
            if (ya > yb) return 0;
            // Obtem intervalos em ya e yb; como nao ha cruzamentos no interior, a uniao tem inclinacao constante
            vector<array<ll, 4>> segs; // L_a, R_a, L_b, R_b
            for (int i = 0; i < n; i++) {
                ll La, Ra, Lb, Rb;
                if (oct_interval(knights[i], rad[i], ya, La, Ra) &&
                    oct_interval(knights[i], rad[i], yb, Lb, Rb)) {
                    segs.push_back({La, Ra, Lb, Rb});
                }
            }
            if (segs.empty()) return 0;
            sort(segs.begin(), segs.end(), [](const auto& u, const auto& v) {
                if (u[0] + u[2] != v[0] + v[2]) return u[0] + u[2] < v[0] + v[2];
                return u[1] + u[3] < v[1] + v[3];
            });
            ll res = 0;
            ll curLa = segs[0][0], curRa = segs[0][1];
            ll curLb = segs[0][2], curRb = segs[0][3];
            auto flush = [&]() {
                int a = (ya == yb) ? 0 : (int)((curLb - curLa) / (yb - ya));
                int b = (ya == yb) ? 0 : (int)((curRb - curRa) / (yb - ya));
                res += sum_linear_strip(ya, yb, curLa, a, curRa, b, p);
            };
            for (size_t i = 1; i < segs.size(); i++) {
                if (segs[i][0] <= curRa + 1 && segs[i][2] <= curRb + 1) {
                    curRa = max(curRa, segs[i][1]);
                    curRb = max(curRb, segs[i][3]);
                } else {
                    flush();
                    curLa = segs[i][0]; curRa = segs[i][1];
                    curLb = segs[i][2]; curRb = segs[i][3];
                }
            }
            flush();
            return res;
        };

        for (size_t i = 0; i + 1 < ys.size(); i++) {
            ll a = max(ys[i], y_min);
            ll b = ys[i + 1] - 1;
            if (a <= b) {
                ans += eval_strip(a, a);
                if (a + 1 <= b) ans += eval_strip(a + 1, b);
            }
        }
        if (!ys.empty() && ys.back() >= y_min) {
            ans += eval_strip(ys.back(), ys.back());
        }
    }
    return ans;
}

vector<pair<ll, ll>> get_row_intervals(const vector<Knight>& knights, ll D, ll y, int p) {
    vector<pair<ll, ll>> segs;
    for (const auto& k : knights) {
        int kpar = (int)((k.x + k.y + D) & 1);
        ll r = (kpar == p) ? D : (D - 1);
        ll L, R;
        if (oct_interval(k, r, y, L, R)) segs.push_back({L, R});
    }
    sort(segs.begin(), segs.end());
    vector<pair<ll, ll>> merged;
    for (auto [L, R] : segs) {
        if (merged.empty() || L > merged.back().second + 1) merged.push_back({L, R});
        else merged.back().second = max(merged.back().second, R);
    }
    return merged;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<Knight> knights(N);
    for (int i = 0; i < N; i++) cin >> knights[i].x >> knights[i].y;

    // BFS exato para distancias 0..4
    map<pair<ll, ll>, int> dist_small;
    queue<pair<ll, ll>> q;
    for (const auto& k : knights) {
        dist_small[{k.x, k.y}] = 0;
        q.push({k.x, k.y});
    }
    const int dx[8] = {1, 1, -1, -1, 2, 2, -2, -2};
    const int dy[8] = {2, -2, 2, -2, 1, -1, 1, -1};
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        int d = dist_small[{x, y}];
        if (d == 4) continue;
        for (int dir = 0; dir < 8; dir++) {
            pair<ll, ll> nxt = {x + dx[dir], y + dy[dir]};
            if (!dist_small.count(nxt)) {
                dist_small[nxt] = d + 1;
                q.push(nxt);
            }
        }
    }

    vector<tuple<int, ll, ll>> small_pts;
    for (auto& [pt, d] : dist_small) {
        small_pts.push_back({d, -pt.second, pt.first});
    }
    sort(small_pts.begin(), small_pts.end());
    ll small_cnt = (ll)small_pts.size();

    ll min_y_k = knights[0].y, max_y_k = knights[0].y;
    for (const auto& k : knights) {
        min_y_k = min(min_y_k, k.y);
        max_y_k = max(max_y_k, k.y);
    }

    int Q;
    cin >> Q;
    while (Q--) {
        ll K;
        cin >> K;
        if (K <= small_cnt) {
            auto [d, ny, x] = small_pts[K - 1];
            cout << x << ' ' << -ny << '\n';
            continue;
        }

        // Busca binaria em D >= 5
        ll lo = 5, hi = 20000;
        while (lo < hi) {
            ll mid = (lo + hi) / 2;
            if (count_le(knights, mid, min_y_k - 2 * mid - 5) >= K) hi = mid;
            else lo = mid + 1;
        }
        ll D = lo;
        ll prev_cnt = (D == 5) ? small_cnt : count_le(knights, D - 1, min_y_k - 2 * D - 5);
        ll rem = K - prev_cnt; // 1-indexed dentro da camada D

        // Busca binaria em Y (decrescente: queremos o maior Y tal que count_layer(>= Y) >= rem)
        ll ylo = min_y_k - 2 * D, yhi = max_y_k + 2 * D;
        auto count_layer_ge = [&](ll y0) {
            return count_le(knights, D, y0) - count_le(knights, D - 1, y0);
        };
        while (ylo < yhi) {
            ll mid = ylo + (yhi - ylo + 1) / 2;
            if (count_layer_ge(mid) >= rem) ylo = mid;
            else yhi = mid - 1;
        }
        ll Y = ylo;
        rem -= count_layer_ge(Y + 1); // 1-indexed na linha Y

        // Coleta intervalos validos na linha Y (uniao de D menos uniao de D-1) para ambas paridades
        vector<tuple<ll, ll, int>> valid_segs; // L, R, x_par
        for (int p = 0; p < 2; p++) {
            auto segD = get_row_intervals(knights, D, Y, p);
            auto segPrev = get_row_intervals(knights, D - 1, Y, p);
            int x_par = (int)((p ^ (Y & 1)) & 1);
            size_t j = 0;
            for (auto [L, R] : segD) {
                ll cur = L;
                while (j < segPrev.size() && segPrev[j].second < cur) j++;
                while (j < segPrev.size() && segPrev[j].first <= R) {
                    if (segPrev[j].first > cur) {
                        valid_segs.push_back({cur, segPrev[j].first - 1, x_par});
                    }
                    cur = max(cur, segPrev[j].second + 1);
                    if (segPrev[j].second <= R) j++;
                    else break;
                }
                if (cur <= R) valid_segs.push_back({cur, R, x_par});
            }
        }
        // Como as paridades de x sao disjuntas, podemos achar o rem-esimo x com busca binaria em X
        ll xlo = -2e9, xhi = 2e9;
        auto count_x_le = [&](ll x_lim) {
            ll c = 0;
            for (auto [L, R, xp] : valid_segs) {
                if (L <= x_lim) c += count_x(L, min(R, x_lim), xp);
            }
            return c;
        };
        while (xlo < xhi) {
            ll mid = xlo + (xhi - xlo) / 2;
            if (count_x_le(mid) >= rem) xhi = mid;
            else xlo = mid + 1;
        }
        cout << xlo << ' ' << Y << '\n';
    }
    return 0;
}
