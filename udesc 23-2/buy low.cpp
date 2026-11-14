#include <iostream>
#include <queue>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    priority_queue<long long, vector<long long>, greater<long long>> min_heap;
    long long max_profit = 0;

    for (int i = 0; i < n; ++i) {
        long long price;
        cin >> price;

        if (!min_heap.empty() && min_heap.top() < price) {
            max_profit += price - min_heap.top();
            min_heap.pop();
            // Insere duas vezes: uma para permitir estender a venda anterior
            // e outra para representar uma nova compra no dia atual.
            min_heap.push(price);
            min_heap.push(price);
        } else {
            min_heap.push(price);
        }
    }

    cout << max_profit << '\n';
    return 0;
}
