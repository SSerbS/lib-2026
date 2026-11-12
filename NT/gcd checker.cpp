void solve() {
    long long a, b;
    cin >> a >> b;

    if (a == b) {
        cout << 0 << "\n";
        return;
    }

    if (std::gcd(a, b) == 1) {
        cout << 1 << "\n";
        cout << b - a << "\n";
        return;
    }

    long long limit = min(b - 1, a + 500);
    for (long long c = a + 1; c <= limit; ++c) {
        if (std::gcd(a, c) == 1 && std::gcd(c, b) == 1) {
            cout << 2 << "\n";
            cout << (c - a) << " " << (b - c) << "\n";
            return;
        }
    }

    long long a1 = a + 1;
    limit = min(b - 1, a1 + 500);
    for (long long c = a1 + 1; c <= limit; ++c) {
        if (std::gcd(a1, c) == 1 && std::gcd(c, b) == 1) {
            cout << 3 << "\n";
            cout << 1 << " " << (c - a1) << " " << (b - c) << "\n";
            return;
        }
    }
}
