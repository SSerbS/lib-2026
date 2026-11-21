#include <bits/stdc++.h>
using namespace std;

struct Pt {
    long long x, y;
};

int half_plane(long long dx, long long dy) {
    return (dy > 0 || (dy == 0 && dx > 0)) ? 0 : 1;
}

bool inside_poly(const vector<Pt>& poly, Pt p) {
    bool in = false;
    int n = (int)poly.size();
    for (int i = 0; i < n; i++) {
        Pt a = poly[i], b = poly[(i + 1) % n];
        if ((a.y > p.y) != (b.y > p.y)) {
            if (a.y > b.y) swap(a, b);
            // Testa se p.x < a.x + (b.x - a.x) * (p.y - a.y) / (b.y - a.y)
            if ((p.x - a.x) * (b.y - a.y) < (b.x - a.x) * (p.y - a.y)) {
                in = !in;
            }
        }
    }
    return in;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<Pt> pts(N);
    for (int i = 0; i < N; i++) cin >> pts[i].x >> pts[i].y;

    vector<int> to(2 * M), from(2 * M);
    vector<vector<int>> adj(N);
    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        from[2 * i] = u; to[2 * i] = v;
        from[2 * i + 1] = v; to[2 * i + 1] = u;
        adj[u].push_back(2 * i);
        adj[v].push_back(2 * i + 1);
    }

    vector<int> nxt_edge(2 * M);
    for (int u = 0; u < N; u++) {
        auto& edges = adj[u];
        sort(edges.begin(), edges.end(), [&](int e1, int e2) {
            long long dx1 = pts[to[e1]].x - pts[u].x, dy1 = pts[to[e1]].y - pts[u].y;
            long long dx2 = pts[to[e2]].x - pts[u].x, dy2 = pts[to[e2]].y - pts[u].y;
            int h1 = half_plane(dx1, dy1), h2 = half_plane(dx2, dy2);
            if (h1 != h2) return h1 < h2;
            return dx1 * dy2 - dy1 * dx2 > 0;
        });
        int sz = (int)edges.size();
        for (int i = 0; i < sz; i++) {
            int rev_in = edges[i] ^ 1;
            int next_out = edges[(i - 1 + sz) % sz];
            nxt_edge[rev_in] = next_out;
        }
    }

    vector<uint8_t> vis(2 * M, 0);
    vector<vector<Pt>> faces;
    for (int e = 0; e < 2 * M; e++) {
        if (vis[e]) continue;
        vector<Pt> poly;
        int cur = e;
        while (!vis[cur]) {
            vis[cur] = 1;
            poly.push_back(pts[from[cur]]);
            cur = nxt_edge[cur];
        }
        long long area2 = 0;
        int k = (int)poly.size();
        for (int i = 0; i < k; i++) {
            Pt a = poly[i], b = poly[(i + 1) % k];
            area2 += a.x * b.y - a.y * b.x;
        }
        if (area2 > 0) faces.push_back(move(poly));
    }

    int K;
    cin >> K;
    string ans;
    ans.reserve(K);
    for (int i = 0; i < K; i++) {
        Pt q;
        cin >> q.x >> q.y;
        bool trapped = false;
        for (const auto& f : faces) {
            if (inside_poly(f, q)) {
                trapped = true;
                break;
            }
        }
        ans.push_back(trapped ? 'P' : 'G');
    }
    cout << ans << '\n';
    return 0;
}
