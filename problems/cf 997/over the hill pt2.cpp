#include <bits/stdc++.h>
using namespace std;

static constexpr int MOD = 37;

int char_to_val(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= '0' && c <= '9') return 26 + (c - '0');
    return 36; // ' '
}

int mod_inv(int a) {
    a = (a % MOD + MOD) % MOD;
    int res = 1, e = MOD - 2;
    while (e > 0) {
        if (e & 1) res = res * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line_n, plain, cipher;
    if (!getline(cin, line_n)) return 0;
    int n = stoi(line_n);
    getline(cin, plain);
    getline(cin, cipher);

    int k = (int)plain.size() / n;
    // Matriz aumentada k x (2n): primeiras n colunas = blocos de plaintext,
    // ultimas n colunas = blocos de ciphertext
    vector<vector<int>> M(k, vector<int>(2 * n, 0));
    for (int b = 0; b < k; b++) {
        for (int j = 0; j < n; j++) {
            M[b][j] = char_to_val(plain[b * n + j]);
            M[b][n + j] = char_to_val(cipher[b * n + j]);
        }
    }

    int rank = 0;
    for (int col = 0; col < n && rank < k; col++) {
        int piv = -1;
        for (int row = rank; row < k; row++) {
            if (M[row][col] != 0) {
                piv = row;
                break;
            }
        }
        if (piv == -1) continue;

        swap(M[rank], M[piv]);
        int inv = mod_inv(M[rank][col]);
        for (int j = col; j < 2 * n; j++) {
            M[rank][j] = M[rank][j] * inv % MOD;
        }

        for (int row = 0; row < k; row++) {
            if (row != rank && M[row][col] != 0) {
                int factor = M[row][col];
                for (int j = col; j < 2 * n; j++) {
                    M[row][j] = (M[row][j] - factor * M[rank][j]) % MOD;
                    if (M[row][j] < 0) M[row][j] += MOD;
                }
            }
        }
        rank++;
    }

    for (int row = rank; row < k; row++) {
        for (int j = n; j < 2 * n; j++) {
            if (M[row][j] != 0) {
                cout << "No solution\n";
                return 0;
            }
        }
    }

    if (rank < n) {
        cout << "Too many solutions\n";
        return 0;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << M[j][n + i] << (j + 1 == n ? '\n' : ' ');
        }
    }
    return 0;
}
