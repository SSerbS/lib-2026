#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> t(n + 1), s(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> t[i];
        s[i] = t[i];
    }
    sort(s.begin() + 1, s.end());

    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 1; i <= n; i++) {
        if (t[i] != s[i]) {
            adj[t[i]].push_back({s[i], i});
        }
    }

    vector<vector<int>> cycles;
    vector<int> ptr(n + 1, 0);

    for (int start = 1; start <= n; start++) {
        if (ptr[start] == (int)adj[start].size()) continue;
        vector<pair<int, int>> st;
        vector<int> cyc;
        st.push_back({start, -1});
        while (!st.empty()) {
            int u = st.back().first;
            if (ptr[u] < (int)adj[u].size()) {
                auto [v, id] = adj[u][ptr[u]++];
                st.push_back({v, id});
            } else {
                int id = st.back().second;
                st.pop_back();
                if (id != -1) cyc.push_back(id);
            }
        }
        reverse(cyc.begin(), cyc.end());
        cycles.push_back(move(cyc));
    }

    if (cycles.empty()) {
        cout << "0\n";
    } else if (cycles.size() == 1) {
        cout << "1\n" << cycles[0].size() << "\n";
        for (int i = 0; i < (int)cycles[0].size(); i++) {
            cout << cycles[0][i] << (i + 1 == (int)cycles[0].size() ? '\n' : ' ');
        }
    } else {
        vector<int> op1, op2;
        for (auto& c : cycles) {
            for (int x : c) op1.push_back(x);
        }
        for (int i = (int)cycles.size() - 1; i >= 0; i--) {
            op2.push_back(cycles[i].back());
        }
        cout << "2\n";
        cout << op1.size() << "\n";
        for (int i = 0; i < (int)op1.size(); i++)
            cout << op1[i] << (i + 1 == (int)op1.size() ? '\n' : ' ');
        cout << op2.size() << "\n";
        for (int i = 0; i < (int)op2.size(); i++)
            cout << op2[i] << (i + 1 == (int)op2.size() ? '\n' : ' ');
    }
    return 0;
}
