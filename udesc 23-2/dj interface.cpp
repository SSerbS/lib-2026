#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long d, ix, iy, fx, fy;
    if (!(cin >> d >> ix >> iy >> fx >> fy)) return 0;

    long long ux2 = 2 * ix - d, uy2 = 2 * iy - d;
    long long vx2 = 2 * fx - d, vy2 = 2 * fy - d;

    if (ux2 * ux2 + uy2 * uy2 > d * d || vx2 * vx2 + vy2 * vy2 > d * d) {
        cout << 0 << "\n";
        return 0;
    }

    double ux = ix - d / 2.0, uy = iy - d / 2.0;
    double vx = fx - d / 2.0, vy = fy - d / 2.0;

    double cross = ux * vy - uy * vx;
    double dot = ux * vx + uy * vy;

    // Rotação no sentido horário avança a música (positivo)
    double angle_cw = atan2(-cross, dot);
    double seconds = (angle_cw / (2.0 * acos(-1.0))) * 1.8;

    cout << fixed << setprecision(6) << seconds << "\n";

    return 0;
}
