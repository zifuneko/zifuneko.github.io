
#include<bits/stdc++.h>
using namespace std;
#define int long long

struct Hash {
    int base1 = 13331, base2 = 6151, mod1 = 1e9 + 7, mod2 = 1e9 + 9;
    vector<int> h1, h2, p1, p2;
    void init(string s) {
        h1.assign(s.size() + 1, 0);
        h2.assign(s.size() + 1, 0);
        p1.assign(s.size() + 1, 0);
        p2.assign(s.size() + 1, 0);
        p1[0] = p2[0] = 1;
        for(int i = 0; s[i]; ++i) { // 变为 1-based
            (h1[i + 1] = h1[i] * base1 + s[i]) %= mod1;
            (p1[i + 1] = p1[i] * base1) %= mod1;
            (h2[i + 1] = h2[i] * base2 + s[i]) %= mod2;
            (p2[i + 1] = p2[i] * base2) %= mod2; 
        }
    }
    pair<int, int> get_hash(int l, int r) {
        int res1 = (h1[r] - h1[l - 1] * p1[r - l + 1] % mod1 + mod1) % mod1;
        int res2 = (h2[r] - h2[l - 1] * p2[r - l + 1] % mod2 + mod2) % mod2;
        return {res1, res2};
    }
} sk;

map<pair<int, int>, int> p;
signed main() {
    int n; cin >> n;
    while(n--) {
        string s; cin >> s;
        sk.init(s);
        p[sk.get_hash(1, s.size())]++;
    } cout << p.size();
    return 0;
}