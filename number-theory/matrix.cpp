template<class T, int N> 
struct Matrix {
    typedef Matrix M;
    array<array<T, N>, N> d{};
    M operator*(const M& m) const {
        M a;
        for (int i = 0; i < N; i++) 
            for (int j = 0; j < N; j++)
                for (int k = 0; k < N; k++) 
                    a.d[i][k] += d[i][j] * m.d[j][k];
        return a;
    }
    array<T, N> operator*(const array<T, N>& vec) const {
        array<T, N> ret{};
        for (int i = 0; i < N; i++) 
            for (int j = 0; j < N; j++) 
                ret[i] += d[i][j] * vec[j];
        return ret;
    }
    M operator^(int p) const {
        assert(p >= 0);
        M a, b(*this);
        for (int i = 0; i < N; i++) a.d[i][i] = 1;
            while (p) {
                if (p&1) a = a*b;
                b = b*b;
                p >>= 1;
          }
        return a;
    }
};