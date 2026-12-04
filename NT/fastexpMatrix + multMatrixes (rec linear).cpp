#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Matriz Quadrada Generica (D x D) + Exponenciacao Rapida - O(D^3 log exp)
struct Matrix {
    int n;
    ll mod;
    vector<vector<ll>> m;

    Matrix(int n, ll mod, bool ident = false)
        : n(n), mod(mod), m(n, vector<ll>(n, 0)) {
        if (ident) {
            for (int i = 0; i < n; i++) m[i][i] = 1 % mod;
        }
    }

    Matrix operator*(const Matrix& o) const {
        Matrix res(n, mod, false);
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < n; k++) {
                if (m[i][k] == 0) continue; // Acelera matrizes esparsas de recorrencia
                ll aik = m[i][k];
                for (int j = 0; j < n; j++) {
                    res.m[i][j] = (res.m[i][j] + aik * o.m[k][j]) % mod;
                }
            }
        }
        return res;
    }
};

Matrix mat_pow(Matrix base, ll exp) {
    Matrix ans(base.n, base.mod, true);
    for (int i = 0; i < base.n; i++)
        for (int j = 0; j < base.n; j++)
            base.m[i][j] = (base.m[i][j] % base.mod + base.mod) % base.mod;

    while (exp > 0) {
        if (exp & 1) ans = ans * base;
        if (exp > 1) base = base * base;
        exp >>= 1;
    }
    return ans;
}

// Resolve qualquer recorrencia linear de ordem D em O(D^3 log k):
//   f[n] = c[0]*f[n-1] + c[1]*f[n-2] + ... + c[D-1]*f[n-D] (mod M)
//
// Parametros:
//   init: casos base em ordem crescente  -> {f[0], f[1], ..., f[D-1]}
//   coef: coeficientes da formula        -> {c[0], c[1], ..., c[D-1]}
//         (c[0] multiplica o termo mais recente f[n-1]; c[D-1] o mais antigo f[n-D])
//   k:    indice desejado (0-indexado)
//   mod:  modulo
//
// Exemplo 1 (Fibonacci): f[n] = 1*f[n-1] + 1*f[n-2], com f[0]=0, f[1]=1
//   linear_recurrence({0, 1}, {1, 1}, k, mod)
//
// Exemplo 2 (Dice Combinations): f[n] = soma dos ultimos 6, f[0]=1
//   linear_recurrence({1, 1, 2, 4, 8, 16}, {1, 1, 1, 1, 1, 1}, k, mod)
ll linear_recurrence(const vector<ll>& init, const vector<ll>& coef, ll k, ll mod) {
    int d = init.size();
    if (mod == 1) return 0;

    // Se k ja e um dos casos base, retorna direto (garantindo resultado >= 0)
    if (k < d) return (init[k] % mod + mod) % mod;

    // Monta a matriz de transicao T (D x D) que avanca o estado em 1 passo:
    //
    //   [ c[0]  c[1]  c[2] ... c[D-1] ]   [ f[n-1] ]     [ f[n]   ]  <- calcula o novo termo
    //   [  1     0     0   ...   0    ]   [ f[n-2] ]     [ f[n-1] ]  <- empurra f[n-1] p/ baixo
    //   [  0     1     0   ...   0    ] * [ f[n-3] ]  =  [ f[n-2] ]  <- empurra f[n-2] p/ baixo
    //   [  ...   ...   ... ...  ...   ]   [  ...   ]     [  ...   ]
    //   [  0     0     0   ...   0    ]   [ f[n-D] ]     [ f[n-D+1]]
    Matrix T(d, mod, false);
    for (int j = 0; j < d; j++)
        T.m[0][j] = (coef[j] % mod + mod) % mod; // Linha 0: aplica a formula da recorrencia
    for (int i = 1; i < d; i++)
        T.m[i][i - 1] = 1;                       // Subdiagonal: desloca os termos anteriores

    // Nosso vetor inicial ja esta no indice (d - 1): [f[d-1], f[d-2], ..., f[0]]^T.
    // Para chegar em f[k], precisamos dar exatamente (k - (d - 1)) passos.
    Matrix P = mat_pow(T, k - (d - 1));

    // O resultado final f[k] fica no topo do vetor resultante: (P * vetor_inicial)[0].
    // Em vez de multiplicar a matriz inteira, fazemos so o produto escalar da linha 0 de P
    // com o vetor inicial (que e o 'init' lido de tras para frente: f[d-1] ate f[0]).
    ll ans = 0;
    for (int j = 0; j < d; j++) {
        ll val = (init[d - 1 - j] % mod + mod) % mod;
        ans = (ans + P.m[0][j] * val) % mod;
    }
    return ans;
}
