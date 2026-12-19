/* phi[i] -> cnt of numbers <= i which are coprime to i */
const int L = 5e6 + 10;
vector<int> phi(L);
void pre() {
    for (int i = 0; i < L; i++) phi[i] = i;
    for (int i = 2; i < L; i++) {
        if (phi[i] == i) {
            for (int j = i; j < L; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }
}