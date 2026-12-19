struct DSU {
    vector<int> par, sz;
    DSU(int n) : par(n), sz(n, 1) { iota(par.begin(), par.end(), 0); }
    int find(int x) { return (par[x] == x ? x : par[x] = find(par[x])); }
    bool unite(int x, int y) {
        int x_root = find(x), y_root = find(y);
        if (x_root == y_root)
            return false;
        if (sz[x_root] < sz[y_root])
            swap(x_root, y_root);
        sz[x_root] += sz[y_root];
        par[y_root] = x_root;
        return true;
    }
};