#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// SOS DP (Sum over Subsets) - Soma em submasks / supermasks e Inversa (Mobius)
// Calcula F[x] = sum(A[i]) para todo i submask de x (ou supermask).
// Equivalente a prefix sum em N dimensoes (cada bit = 1 eixo).
// Complexidade: O(N * 2^N) tempo | O(2^N) espaco.
//
// Utilidade / Casos de uso (full = (1 << n) - 1):
// - Contar elementos contidos em mask (i & mask == i): F[mask] (via sos_sub)
// - Contar disjuntos de mask (i & mask == 0):          F[full ^ mask] (via sos_sub)
// - Pelo menos 1 bit em comum (i & mask != 0):         total - F[full ^ mask]
// - Subconjuntos com OR exato == mask:  eleve/combine no espaco de sos_sub e aplique sos_sub_inv
// - Subconjuntos com AND exato == mask: eleve/combine no espaco de sos_sup e aplique sos_sup_inv
// - Max/Min em submasks: trocar '+=' por max()/min() (nao possui inversa)
// Obs: Ordem dos loops (bit 'i' fora, mascara 'x' dentro) e obrigatoria!

// Soma sobre submasks: f[x] = sum_{i submask de x} a[i]
void sos_sub(vector<ll>& f, int n) {
    for (int i = 0; i < n; i++)
        for (int x = 0; x < (1 << n); x++)
            if (x & (1 << i)) f[x] += f[x ^ (1 << i)];
}

// Inversa (Mobius) de submasks: recupera a[x] a partir de f[x]
void sos_sub_inv(vector<ll>& f, int n) {
    for (int i = 0; i < n; i++)
        for (int x = 0; x < (1 << n); x++)
            if (x & (1 << i)) f[x] -= f[x ^ (1 << i)];
}

// Soma sobre supermasks: f[x] = sum_{i supermask de x (i & x == x)} a[i]
void sos_sup(vector<ll>& f, int n) {
    for (int i = 0; i < n; i++)
        for (int x = (1 << n) - 1; x >= 0; x--)
            if (!(x & (1 << i))) f[x] += f[x ^ (1 << i)];
}

// Inversa (Mobius) de supermasks: recupera a[x] a partir de f[x]
void sos_sup_inv(vector<ll>& f, int n) {
    for (int i = 0; i < n; i++)
        for (int x = (1 << n) - 1; x >= 0; x--)
            if (!(x & (1 << i))) f[x] -= f[x ^ (1 << i)];
}
