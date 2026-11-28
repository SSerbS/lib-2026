#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> last_sender(N + 1, 0);
    vector<int> received(N + 1, 0);

    for (int i = 0; i < M; ++i) {
        int s;
        cin >> s;

        int r;
        if (last_sender[s] != 0) {
            r = last_sender[s];
        } else {
            r = (s == N) ? 1 : s + 1;
        }

        received[r]++;
        last_sender[r] = s;
    }

    for (int i = 1; i <= N; ++i) {
        cout << received[i] << (i == N ? "\n" : " ");
    }

    return 0;
}
