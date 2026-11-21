#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a;
    cin >> a;

    int H, W;
    if (a <= 90) {
        H = 1;
        W = a;
    } else {
        W = (a <= 228 ? 25 : 76);
        H = (a + W - 1) / W;
        while ((H * W - a) % 3 != 0) H++;
    }

    int gh = H + 4, gw = W + 4;
    vector<string> g(gh, string(gw, '.'));

    auto put2x3 = [&](int r, int c) {
        g[r][c] = 'O'; g[r][c + 1] = '#'; g[r][c + 2] = '#';
        g[r + 1][c] = '#'; g[r + 1][c + 1] = '#'; g[r + 1][c + 2] = 'O';
    };
    auto put3x2 = [&](int r, int c) {
        g[r][c] = 'O'; g[r][c + 1] = '#';
        g[r + 1][c] = '#'; g[r + 1][c + 1] = '#';
        g[r + 2][c] = '#'; g[r + 2][c + 1] = 'O';
    };

    int bw = (W + 2) / 3;
    int bh = (H + 2) / 3;

    // Parede superior (avança no canto superior direito)
    for (int i = 0; i < bw; i++) put2x3(0, 2 + 3 * i);
    // Parede direita (avança no canto inferior direito)
    for (int i = 0; i < bh; i++) put3x2(2 + 3 * i, W + 2);
    // Parede inferior (avança no canto inferior esquerdo)
    for (int i = 0; i < bw; i++) put2x3(H + 2, W + 2 - 3 * (i + 1));
    // Parede esquerda (avança no canto superior esquerdo)
    for (int i = 0; i < bh; i++) put3x2(H + 2 - 3 * (i + 1), 0);

    // Preencher o excesso r = H * W - a no canto inferior direito do interior
    int r = H * W - a;
    int col = W + 1;
    while (r >= 6) {
        put3x2(H - 1, col - 1);
        col -= 2;
        r -= 6;
    }
    if (r == 3) {
        g[H][col] = '#';
        g[H + 1][col - 1] = '#';
        g[H + 1][col] = 'O';
    }

    cout << gh << " " << gw << "\n";
    for (int i = 0; i < gh; i++) cout << g[i] << "\n";
    return 0;
}
