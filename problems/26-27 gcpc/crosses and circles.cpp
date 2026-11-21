#include <bits/stdc++.h>
using namespace std;

int main() {
    auto play = [](int r, int c) {
        cout << r << " " << c << endl;
        int nr, nc;
        if (!(cin >> nr >> nc) || (nr == 0 && nc == 0)) exit(0);
        return pair<int, int>{nr, nc};
    };

    auto [r1, c1] = play(30, 21);
    pair<int, int> w1, w2;

    if (r1 != 30) {
        auto [r2, c2] = play(30, 22);
        w1 = {30, 20};
        w2 = {30, 23};
        if (make_pair(r2, c2) == w1) play(w2.first, w2.second);
        else play(w1.first, w1.second);
    } else {
        auto [r2, c2] = play(31, 21);
        w1 = {29, 21};
        w2 = {32, 21};
        if (make_pair(r2, c2) == w1) play(w2.first, w2.second);
        else play(w1.first, w1.second);
    }
    return 0;
}
