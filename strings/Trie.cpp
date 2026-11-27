#include <array>
#include <string>
#include <vector>

using namespace std;

template <int ALPHA = 26, char BASE = 'a'>
struct Trie {
    struct Node {
        array<int, ALPHA> next{}; // 0 = aresta inexistente
        int pref = 0;             // qtd de strings que passam por este nó
        int end = 0;              // qtd de strings que terminam neste nó
    };

    vector<Node> t;

    explicit Trie(int max_nodes = 0) {
        if (max_nodes > 0) t.reserve(max_nodes + 1);
        t.emplace_back(); // raiz = 0
    }

    void clear() {
        t.clear();
        t.emplace_back();
    }

    void insert(const string& s) {
        int u = 0;
        t[u].pref++;
        for (char ch : s) {
            int c = ch - BASE;
            if (!t[u].next[c]) {
                t[u].next[c] = (int)t.size();
                t.emplace_back();
            }
            u = t[u].next[c];
            t[u].pref++;
        }
        t[u].end++;
    }

    int count_exact(const string& s) const {
        int u = 0;
        for (char ch : s) {
            int c = ch - BASE;
            if (!t[u].next[c]) return 0;
            u = t[u].next[c];
        }
        return t[u].end;
    }

    int count_prefix(const string& s) const {
        int u = 0;
        for (char ch : s) {
            int c = ch - BASE;
            if (!t[u].next[c]) return 0;
            u = t[u].next[c];
        }
        return t[u].pref;
    }

    bool erase(const string& s) {
        if (count_exact(s) == 0) return false;
        int u = 0;
        t[u].pref--;
        for (char ch : s) {
            int c = ch - BASE;
            u = t[u].next[c];
            t[u].pref--;
        }
        t[u].end--;
        return true;
    }

    // Maior prefixo comum entre 's' e alguma string ativa na Trie
    int longest_common_prefix(const string& s) const {
        int u = 0, len = 0;
        for (char ch : s) {
            int c = ch - BASE;
            int v = t[u].next[c];
            if (!v || t[v].pref == 0) break;
            u = v;
            len++;
        }
        return len;
    }

    // K-ésima menor string lexicográfica (0-indexed)
    string kth(int k) const {
        if (k < 0 || k >= t[0].pref) return "";
        int u = 0;
        string res;
        while (true) {
            if (k < t[u].end) return res;
            k -= t[u].end;
            for (int c = 0; c < ALPHA; c++) {
                int v = t[u].next[c];
                if (v && t[v].pref > 0) {
                    if (k < t[v].pref) {
                        res.push_back(char(BASE + c));
                        u = v;
                        break;
                    }
                    k -= t[v].pref;
                }
            }
        }
    }
};
