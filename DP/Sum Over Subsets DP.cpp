// SOS DP (Sum over Subsets) - Soma em submasks / supermasks
// Calcula F[x] = sum(A[i]) para todo i submask de x (ou supermask).
// Equivalente a prefix sum em N dimensoes (cada bit = 1 eixo).
// Complexidade: O(N * 2^N) tempo | O(2^N) espaco.
//
// Utilidade / Casos de uso:
// - Contar elementos contidos em mask (i & mask == i): F[mask]
// - Contar disjuntos de mask (i & mask == 0): F[full ^ mask]
// - Pelo menos 1 bit em comum (i & mask != 0): total - F[full ^ mask]
// - Max/Min em submasks: trocar '+=' por max()/min() (sem inversa)
// - Inversa (Mobius): trocar '+=' por '-=' (recupera A a partir de F)
// Obs: full = (1 << n) - 1. Ordem dos loops (i fora, x dentro) e fixa.

// Assinatura: recebe vetor f de tamanho (1 << n) e modifica in-place.
void sos_sub(vector<ll>& f, int n) {
    for (int i = 0; i < n; i++)
        for (int x = 0; x < (1 << n); x++)
            if (x & (1 << i)) f[x] += f[x ^ (1 << i)];
}

// Variacao: soma sobre supermasks (i & x == x)
void sos_sup(vector<ll>& f, int n) {
    for (int i = 0; i < n; i++)
        for (int x = (1 << n) - 1; x >= 0; x--)
            if (!(x & (1 << i))) f[x] += f[x ^ (1 << i)];
}
