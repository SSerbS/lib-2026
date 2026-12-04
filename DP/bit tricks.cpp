// Bitmasks & Bit Tricks (C++20/23)
// Operacoes basicas, iteracao de sub/supermascaras, Gosper, SOS DP,
// Gray Code, XOR Basis e extensoes GCC de bitset.
// Cuidados: sempre use 1LL << i para 64 bits; precedence: & | ^ < == !=

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;

// ================= 1. BASICO & IDENTIDADES =================
// Testar bit i:     (x >> i) & 1
// Ligar bit i:      x | (1LL << i)
// Desligar bit i:   x & ~(1LL << i)
// Inverter bit i:   x ^ (1LL << i)
// LSB (menor bit):  x & -x
// Apagar LSB:       x & (x - 1)
// Eh pot. de 2:     x > 0 && (x & (x - 1)) == 0
// Arred. baixo 2^k: x & ~( (1LL << k) - 1 )
//
// Identidades uteis:
// a + b = (a ^ b) + 2 * (a & b)
// a + b = (a | b) + (a & b)
// a ^ b = (a | b) - (a & b)
// -x    = ~x + 1   |   ~x = -x - 1

// ================= 2. BUILTINS & <bit> (C++20) =================
// GCC builtins (int / ll):
// __builtin_popcount(x)   / __builtin_popcountll(x)   (# bits 1)
// __builtin_ctz(x)        / __builtin_ctzll(x)        (zeros dir, x!=0)
// __builtin_clz(x)        / __builtin_clzll(x)        (zeros esq, x!=0)
// __builtin_parity(x)     / __builtin_parityll(x)     (popcount % 2)
//
// C++20 <bit> (requer unsigned: uint32_t / ull):
// popcount(x)       -> # de bits 1
// countr_zero(x)    -> zeros a direita (seguro p/ 0 -> retorna 32/64)
// countl_zero(x)    -> zeros a esquerda (seguro p/ 0 -> retorna 32/64)
// bit_width(x)      -> floor(log2(x)) + 1 (para x = 0 retorna 0)
// has_single_bit(x) -> true se x eh potencia de 2
// bit_floor(x)      -> maior potencia de 2 <= x (0 se x == 0)
// bit_ceil(x)       -> menor potencia de 2 >= x
// rotl(x, s) / rotr(x, s) -> rotacao circular de bits

int msb(ull x) { return x ? 63 - __builtin_clzll(x) : -1; }
int lsb(ull x) { return x ? __builtin_ctzll(x) : -1; }

// ================= 3. ITERACAO EFICIENTE =================

// 3.1 Iterar apenas nos bits ligados: O(popcount(mask))
void iter_bits(ull mask) {
    while (mask) {
        int i = __builtin_ctzll(mask);
        // usa i
        mask &= mask - 1;
    }
}

// 3.2 Submascaras de m (nao inclui 0; para incluir, trate fora)
// Complexidade total para todas m em [0, 2^n): O(3^n)
void iter_submasks(int m) {
    for (int s = m; s; s = (s - 1) & m) {
        // usa submascara s
    }
}

// 3.3 Supermascaras de m dentro de [0, 2^n)
void iter_supermasks(int m, int n) {
    int full = (1 << n);
    for (int s = m; s < full; s = (s + 1) | m) {
        // usa supermascara s
    }
}

// 3.4 Gosper's Hack: todas mascaras de n bits com exatamente k bits 1
// Complexidade: O(C(n, k))
void gosper_hack(int n, int k) {
    if (k == 0 || k > n) return;
    int m = (1 << k) - 1;
    int lim = (1 << n);
    while (m < lim) {
        // usa mascara m
        int c = m & -m;
        int r = m + c;
        m = (((r ^ m) >> 2) / c) | r;
    }
}

// ================= 4. GRAY CODE =================
// g(i) e g(i+1) diferem em exatamente 1 bit.
ull to_gray(ull n) { return n ^ (n >> 1); }

ull from_gray(ull g) {
    ull n = 0;
    for (; g; g >>= 1) n ^= g;
    return n;
}

// ================= 6. XOR BASIS (Espaco Vetorial F2) =================
// Mantem base linear de inteiros de B bits sob operacao XOR.
// Complexidade: O(B) por insercao/consulta.
template <int B = 60>
struct XorBasis {
    ll basis[B] = {};
    int sz = 0;

    bool insert(ll x) {
        for (int i = B - 1; i >= 0; i--) {
            if (!((x >> i) & 1)) continue;
            if (!basis[i]) {
                basis[i] = x;
                sz++;
                return true;
            }
            x ^= basis[i];
        }
        return false; // ja era combinacao linear
    }

    bool can_represent(ll x) const {
        for (int i = B - 1; i >= 0; i--)
            if ((x >> i) & 1) x ^= basis[i];
        return x == 0;
    }

    // Maior XOR possivel combinando elementos da base (com valor inicial x)
    ll max_xor(ll x = 0) const {
        for (int i = B - 1; i >= 0; i--)
            x = max(x, x ^ basis[i]);
        return x;
    }

    // k-esimo menor XOR distinto (0-indexed: k=0 retorna 0)
    // Requer 0 <= k < (1LL << sz)
    ll kth_xor(ll k) const {
        ll res = 0, tot = 1LL << sz;
        for (int i = B - 1; i >= 0; i--) {
            if (!basis[i]) continue;
            tot >>= 1;
            bool bit = (res >> i) & 1;
            if ((k >= tot) != bit) res ^= basis[i];
            if (k >= tot) k -= tot;
        }
        return res;
    }
};

// ================= 7. STD::BITSET TRICKS =================
// Extensoes GCC (muito rapidas, O(N/64) para iterar bits ligados):
// for (int i = bs._Find_first(); i < bs.size(); i = bs._Find_next(i))
//
// Bitset de tamanho dinamico (Knapsack O(N * S / 64)):
// Chama a funcao instanciando a menor potencia de 2 >= max_s.
template <int LEN = 1>
void solve_bitset(int max_s, const vector<int>& w) {
    if (max_s >= LEN) {
        solve_bitset<min(LEN * 2, 1 << 20)>(max_s, w);
        return;
    }
    bitset<LEN> dp;
    dp[0] = 1;
    for (int x : w) dp |= (dp << x);
    // dp[s] == 1 se soma s eh alcancavel
}
