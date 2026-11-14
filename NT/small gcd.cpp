#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXV = 100000;
vector<int> divisors[MAXV + 1];

// Pré-calcula todos os divisores de 1 até MAXV em O(M log M)
void precompute_divisors() {
    for (int i = 1; i <= MAXV; ++i) {
        for (int j = i; j <= MAXV; j += i) {
            divisors[j].push_back(i);
        }
    }
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // 1. Ordena o array para garantir que a[i] <= a[j] <= a[k]
    sort(a.begin(), a.end());

    // cnt[d]: quantos elementos já processados são divisíveis por d
    vector<long long> cnt(MAXV + 1, 0);
    // exact_gcd[d]: soma de (n - j) para pares onde d divide gcd(a[i], a[j])
    vector<long long> exact_gcd(MAXV + 1, 0);

    // 2. Conta as contribuições de cada divisor comum
    for (int j = 0; j < n; ++j) {
        long long rem = n - 1 - j; // Quantidade de escolhas para o índice k > j
        for (int d : divisors[a[j]]) {
            exact_gcd[d] += cnt[d] * rem;
            cnt[d]++;
        }
    }

    // 3. Inclusão-Exclusão de trás para frente para achar o GCD exato
    long long ans = 0;
    for (int d = MAXV; d >= 1; --d) {
        for (int mult = 2 * d; mult <= MAXV; mult += d) {
            exact_gcd[d] -= exact_gcd[mult];
        }
        ans += exact_gcd[d] * d;
    }

    cout << ans << "\n";
}

int main() {
    // Otimização de I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    precompute_divisors();

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
