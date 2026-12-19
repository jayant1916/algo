template<class T, class F>
struct RMQ {
    vector<vector<T>> jmp;
    F op;
    RMQ(const vector<T>& V, F f) : jmp(1, V), op(f) {
        for (int pw = 1, k = 1; pw * 2 <= (int)V.size(); pw *= 2, ++k) {
            jmp.emplace_back((int)V.size() - pw * 2 + 1);
            for (int j = 0; j < (int)jmp[k].size(); j++)
                jmp[k][j] = op(jmp[k - 1][j], jmp[k - 1][j + pw]);
        }
    }
    T query(int a, int b) {
        assert(a <= b); // or return inf 
        int dep = 31 - __builtin_clz(b - a + 1);
        return op(jmp[dep][a], jmp[dep][b - (1 << dep) + 1]);
    }
};