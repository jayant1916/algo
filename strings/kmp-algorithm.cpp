vector<int> kmp(vector<int>& pat) {
    int n = (int)pat.size();
    // lps[i] => longest prefix which is also suffix for the sub-pattern [0...i]
    vector<int> lps(n, 0);
    int i = 1, len = 0;
    while (i < n) {
        if (pat[i] == pat[len]) {
            len++, lps[i] = len, i++;
        } else {
            if (len != 0) len = lps[len - 1];
            else i++;
        }
    }
    return lps;
}