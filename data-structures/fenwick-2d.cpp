/*
    Computes sums a[i,j] for all i<I, j<J, and increases single ele-
    ments a[i,j]. Requires that the elements to be updated are known in advance
    (call fakeUpdate() before init())
*/
struct FT {
    vector<int> s;
    FT(int n) : s(n) {}
    void update(int pos, int dif) { // a[pos] += dif
        for (; pos < (int)s.size(); pos |= pos + 1) s[pos] += dif;
    }
    int query(int pos) { // sum of values in [0, pos)
        int res = 0;
        for (; pos > 0; pos &= pos - 1) res += s[pos-1];
        return res;
    }
    int lower_bound(int sum) { // min pos st sum of [0, pos] >= sum
        // Returns n if no sum is >= sum, or -1 if empty sum is.
        if (sum <= 0) return -1;
        int pos = 0;
        for (int pw = 1 << 25; pw; pw >>= 1) {
            if (pos + pw <= (int)s.size() && s[pos + pw-1] < sum)
                pos += pw, sum -= s[pos-1];
        }
        return pos;
    }
};

struct FT2 { // include the fenwick tree code too
    vector<vector<int>> ys; vector<FT> ft;
    FT2(int limx) : ys(limx) {}
    void fakeUpdate(int x, int y) {
        for (; x < (int)ys.size(); x |= x + 1) ys[x].push_back(y);
    }
    void init() {
        for (auto& v : ys) sort(v.begin(), v.end()), ft.emplace_back((int)v.size());
    }
    int ind(int x, int y) {
        return (int)(lower_bound(ys[x].begin(), ys[x].end(), y) - ys[x].begin());
    }
    void update(int x, int y, int dif) {
        for (; x < (int)ys.size(); x |= x + 1)
            ft[x].update(ind(x, y), dif);
    }
    int query(int x, int y) {
        int sum = 0;
        for (; x; x &= x - 1)
            sum += ft[x-1].query(ind(x-1, y));
        return sum;
    }
};