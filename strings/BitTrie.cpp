template <typename T = int, int BITS = 30>
struct BitTrie {
    struct Node {
        array<int, 2> next{};
        int cnt = 0;
    };

    vector<Node> t;

    explicit BitTrie(int max_elems = 0) {
        if (max_elems > 0) t.reserve(max_elems * BITS + 1);
        t.emplace_back();
    }

    void insert(T x) {
        int u = 0;
        t[u].cnt++;
        for (int b = BITS - 1; b >= 0; b--) {
            int bit = (x >> b) & 1;
            if (!t[u].next[bit]) {
                t[u].next[bit] = (int)t.size();
                t.emplace_back();
            }
            u = t[u].next[bit];
            t[u].cnt++;
        }
    }

    int count(T x) const {
        int u = 0;
        for (int b = BITS - 1; b >= 0; b--) {
            int bit = (x >> b) & 1;
            int v = t[u].next[bit];
            if (!v || t[v].cnt == 0) return 0;
            u = v;
        }
        return t[u].cnt;
    }

    bool erase(T x) {
        if (count(x) == 0) return false;
        int u = 0;
        t[u].cnt--;
        for (int b = BITS - 1; b >= 0; b--) {
            int bit = (x >> b) & 1;
            u = t[u].next[bit];
            t[u].cnt--;
        }
        return true;
    }

    // Retorna o maior valor de (x ^ y) para algum y ativo na Trie
    T max_xor(T x) const {
        if (t[0].cnt == 0) return 0;
        int u = 0;
        T ans = 0;
        for (int b = BITS - 1; b >= 0; b--) {
            int bit = (x >> b) & 1;
            int want = bit ^ 1;
            if (t[u].next[want] && t[t[u].next[want]].cnt > 0) {
                ans |= (T(1) << b);
                u = t[u].next[want];
            } else {
                u = t[u].next[bit];
            }
        }
        return ans;
    }

    // Quantos elementos y ativos satisfazem (x ^ y) < limit
    int count_xor_less(T x, T limit) const {
        int u = 0, ans = 0;
        for (int b = BITS - 1; b >= 0; b--) {
            int bit_x = (x >> b) & 1;
            int bit_l = (limit >> b) & 1;
            if (bit_l) {
                // Escolher bit_y == bit_x garante bit 0 no XOR (< limit)
                int same = t[u].next[bit_x];
                if (same) ans += t[same].cnt;
                u = t[u].next[bit_x ^ 1];
            } else {
                u = t[u].next[bit_x];
            }
            if (!u || t[u].cnt == 0) break;
        }
        return ans;
    }
};
