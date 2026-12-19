const int mod = 998244353;
template<int mod>
struct Mod {
    int x;
    Mod(int y = 0) : Mod(y%mod+mod,0){}
    Mod(int y,int) : x(y<mod?y:y-mod){}
    Mod operator+(Mod b) { return {x + b.x,0}; }
    Mod operator-(Mod b) { return {x - b.x + mod,0}; }
    Mod operator*(Mod b) { return {x * b.x % mod,0}; }
    Mod operator/(Mod b) { return *this * invert(b); }
    Mod invert(Mod a) { return a ^ (mod - 2); }
    Mod operator^(int e) {
        if (!e) return 1;
        Mod r = *this ^ (e / 2); r = r * r;
        return e&1 ? *this * r : r;
    }
};
using mint = Mod<mod>;

const int N = 1e6 + 1; // change as per necessary
vector<mint> fac(N), ifac(N);
void pre() {
    fac[0] = 1;
    for (int i = 1; i < N; i++) fac[i] = fac[i - 1] * i;
    ifac[N - 1] = mint(1) / fac[N - 1];
    for (int i = N - 2; i >= 0; i--) ifac[i] = ifac[i + 1] * (i + 1);
}
mint C(int n, int r) {
    if (r < 0 || r > n) return mint(0);
    return fac[n] * ifac[n - r] * ifac[r];
}