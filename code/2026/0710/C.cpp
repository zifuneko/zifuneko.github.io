#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
const int MOD = 998244353;
int lowbit(int x) { return x & (-x); }
struct BIT {
    int bit[N], n = 0;
    void init(int a) { n = a; }
    void modify(int u, int x) { for(int i = u; i <= n; i += lowbit(i)) bit[i] = (bit[i] + x) % MOD; }
    int query(int u) { int res = 0; for(int i = u; i; i -= lowbit(i)) res = (res + bit[i]) % MOD; return res; }
    int query(int l, int r) { return (query(r) + MOD - query(l - 1)) % MOD; }
};
signed main() {
    int T; cin >> T;
    while(T--) {
        int a, b, p, q, n;
        cin >> a >> b >> p >> q >> n;
        BIT sk; sk.init(N - 4);
        sk.modify(1, a % MOD); sk.modify(2, b % MOD);
        int ans = 0;
        for(int i = 1; i <= n + 1; i++) {
            if (i != 1 && i != 2) {
                int add = (sk.query(i - 1, i - 1) * (p) % MOD + sk.query(i - 2, i - 2) * (q) % MOD) % MOD;
                sk.modify(i, add);
            }
            ans = (ans + p * q % MOD * sk.query(n + 2 - i) * sk.query(i, i) % MOD) % MOD;
        }
        cout << ans << endl;
    }
    return 0;
}