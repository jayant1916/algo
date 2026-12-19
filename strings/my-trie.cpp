struct Trie {
    static constexpr int letters = 26;
    struct node {
        vector<int> nxt;
        int is_a_leaf = 0;
        node() {
            nxt.assign(letters, -1);
        }
    };

    vector<node> t;
    Trie() {
        t.emplace_back();
    }
    void add_string(string& a) {
        int root = 0;
        for (char c : a) {
            int index = c - 'a';
            if (t[root].nxt[index] == -1) {
                t[root].nxt[index] = (int)t.size();
                t.emplace_back();
            }
            root = t[root].nxt[index];
        }
        t[root].is_a_leaf++;
    }
};