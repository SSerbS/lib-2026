#include <bits/stdc++.h>
using namespace std;

const int dx[] = {1, 0, 0, -1};
const int dy[] = {0, 1, -1, 0};
const char dc[] = {'D', 'R', 'L', 'U'};

bool inRange(int x, int y, int n, int m, const vector<string>& grid) {
    return x >= 0 && x < n && y >= 0 && y < m && grid[x][y] != '#';
}

// BFS em Grid - O(N * M)
// Retorna matriz dist (-1 = inalcancavel). Qualquer celula != '#' e transitavel.
// Passe &dir_taken se precisar reconstruir o caminho depois.
vector<vector<int>> bfs_grid(const vector<string>& grid, pair<int, int> src, vector<string>* dir_taken = nullptr) {
    int n = grid.size(), m = grid[0].size();
    vector<vector<int>> dist(n, vector<int>(m, -1));
    if (dir_taken) dir_taken->assign(n, string(m, 0));

    auto [sx, sy] = src;
    if (!inRange(sx, sy, n, m, grid)) return dist;

    queue<pair<int, int>> q;
    dist[sx][sy] = 0;
    q.emplace(sx, sy);

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        for (int i = 0; i < 4; i++) {
            int ax = x + dx[i], ay = y + dy[i];
            if (inRange(ax, ay, n, m, grid) && dist[ax][ay] == -1) {
                dist[ax][ay] = dist[x][y] + 1;
                if (dir_taken) (*dir_taken)[ax][ay] = dc[i];
                q.emplace(ax, ay);
            }
        }
    }
    return dist;
}

// Reconstroi string de movimentos ('D','R','L','U') de src ate dst (requer dist[dst] != -1).
string restore_grid_path(pair<int, int> src, pair<int, int> dst, const vector<string>& dir_taken) {
    string path;
    auto [x, y] = dst;
    while (make_pair(x, y) != src) {
        char c = dir_taken[x][y];
        path.push_back(c);
        int i = string("DRLU").find(c);
        x -= dx[i];
        y -= dy[i];
    }
    reverse(path.begin(), path.end());
    return path;
}
