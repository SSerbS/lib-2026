#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using u64 = uint64_t;

/*
================================================================================
              XOR BASIS / ELIMINACAO GAUSSIANA EM F_2 (64 BITS)
================================================================================
O que faz:
  Mantem um conjunto minimo de ate 64 vetores linearmente independentes sob XOR
  que geram EXATAMENTE os mesmos valores de XOR que todos os N numeros inseridos.

Para que serve (aplicacoes classicas de contest):
1. Checar se um numero X pode ser obtido como XOR de algum subconjunto: can_form(X).
2. Achar o MAIOR (ou menor) XOR possivel de um subconjunto (ou com um valor inicial): max_xor().
3. Quantidade de XORs distintos geraveis pelos subconjuntos: (1ULL << sz).
4. Quantidade de subconjuntos (entre os N inseridos) cujo XOR vale exatamente X:
   -> Se can_form(X) == false: 0.
   -> Se can_form(X) == true:  2^(N - sz)  (faca fpow(2, total_n - sz, MOD)!).
5. Achar o k-esimo menor XOR distinto (0-indexado, onde k = 0 retorna 0): kth_xor(k).
6. Queries de XOR em intervalo/arvore: duas XorBasis podem ser mescladas em O(LOG^2)
   com merge_from(), permitindo colocar dentro de SegTree, Sparse Table ou HLD!
================================================================================
*/

template <int LOG = 64>
struct XorBasis {
    array<u64, LOG> basis{};
    int sz = 0;      // Dimensao da base (vetores independentes)
    int total_n = 0; // Total de elementos tentados via insert()

    // Insere 'x' na base em O(LOG). Retorna true se 'x' era linearmente independente.
    bool insert(u64 x) {
        total_n++;
        for (int b = LOG - 1; b >= 0; b--) {
            if (!((x >> b) & 1)) continue;
            if (!basis[b]) {
                basis[b] = x;
                sz++;
                return true;
            }
            x ^= basis[b];
        }
        return false;
    }

    // Verifica em O(LOG) se 'x' pode ser formado pelo XOR de algum subconjunto.
    bool can_form(u64 x) const {
        for (int b = LOG - 1; b >= 0; b--) {
            if ((x >> b) & 1) x ^= basis[b];
        }
        return x == 0;
    }

    // Maior valor possivel de (init ^ xor_de_algum_subconjunto) em O(LOG).
    u64 max_xor(u64 init = 0) const {
        u64 ans = init;
        for (int b = LOG - 1; b >= 0; b--) {
            ans = max(ans, ans ^ basis[b]);
        }
        return ans;
    }

    // Menor valor possivel de (init ^ xor_de_algum_subconjunto) em O(LOG).
    u64 min_xor(u64 init) const {
        u64 ans = init;
        for (int b = LOG - 1; b >= 0; b--) {
            ans = min(ans, ans ^ basis[b]);
        }
        return ans;
    }

    // k-esimo menor XOR DISTINTO geravel (0-indexado: k = 0 retorna 0) - O(LOG^2).
    // Para 1-indexado (contando o 0 como 1o menor), passe k - 1.
    // Retorna ULLONG_MAX se k >= (1ULL << sz).
    u64 kth_xor(u64 k) const {
        if (sz < 64 && k >= (1ULL << sz)) return ULLONG_MAX;

        // Reduz para forma escalonada reduzida (RREF) em O(LOG^2)
        vector<u64> rref;
        rref.reserve(sz);
        for (int i = 0; i < LOG; i++) {
            if (!basis[i]) continue;
            u64 v = basis[i];
            for (int j = i - 1; j >= 0; j--) {
                if (((v >> j) & 1) && basis[j]) v ^= basis[j];
            }
            rref.push_back(v);
        }

        u64 ans = 0;
        for (int i = 0; i < sz; i++) {
            if ((k >> i) & 1) ans ^= rref[i];
        }
        return ans;
    }

    // Mescla outra base nesta em O(LOG^2) (util para SegTree / HLD / D&C).
    void merge_from(const XorBasis& other) {
        for (int b = 0; b < LOG; b++) {
            if (other.basis[b]) insert(other.basis[b]);
        }
    }
};
