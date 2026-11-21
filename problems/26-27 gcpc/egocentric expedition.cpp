#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    if (!(cin >> t)) return 0;
    const long double SQRT2 = sqrtl(2.0L);

    while (t--) {
        long double d1, d2;
        cout << "? 1 0" << endl;
        cin >> d1;
        cout << "? 1 1" << endl;
        cin >> d2;

        long double u = 1.0L / d1;
        long double v = SQRT2 / d2 - u;
        long double area = 4.0L / (u * u + v * v);

        cout << "! " << llround(area) << endl;
    }
    return 0;
}
