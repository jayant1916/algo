using uint = unsigned long long;
uint modmul(uint a, uint b, uint M) {
    int ret = a * b - M * uint(1.L / M * a * b);
    return ret + M * (ret < 0) - M * (ret >= M);
}
uint modpow(uint b, uint e, uint mod) {
    uint ans = 1;
    for (; e; b = modmul(b, b, mod), e /= 2)
        if (e & 1) ans = modmul(ans, b, mod);
    return ans;
}
bool isPrime(uint n) {
    if (n < 2 || n % 6 % 4 != 1) return (n | 1) == 3;
    uint A[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022},
        s = __builtin_ctzll(n-1), d = n >> s;
    for (uint a : A) {   // ^ count trailing zeroes
        uint p = modpow(a%n, d, n), i = s;
        while (p != 1 && p != n - 1 && a % n && i--)
            p = modmul(p, p, n);
        if (p != n-1 && i != s) return 0;
    }
    return 1;
}
uint pollard(uint n) {
    uint x = 0, y = 0, t = 30, prd = 2, i = 1, q;
    auto f = [&](uint x) { return modmul(x, x, n) + i; };
    while (t++ % 40 || __gcd(prd, n) == 1) {
        if (x == y) x = ++i, y = f(x);
        if ((q = modmul(prd, max(x,y) - min(x,y), n))) prd = q;
        x = f(x), y = f(f(y));
    }
    return __gcd(prd, n);
}
vector<uint> factor(uint n) {
    if (n == 1) return {};
    if (isPrime(n)) return {n};
    uint x = pollard(n);
    auto l = factor(x), r = factor(n / x);
    l.insert(l.end(), r.begin(), r.end());
    return l;
}