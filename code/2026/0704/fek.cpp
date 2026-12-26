
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e5 + 5;
int lowbit(int x) { return x & (-x); }
struct BIT {
    int bit[N], n = 0;
    void init(int a) { n = a; }
    void modify(int u, int x) { for(int i = u; i <= n; i += lowbit(i)) bit[i] += x; }
    int query(int u) { int res = 0; for(int i = u; i; i -= lowbit(i)) res += bit[i]; return res; }
    int query(int l, int r) { return query(r) - query(l - 1); }
} sk;

signed main() {
    ios::sync_with_stdio(false);
    int n, w; cin >> n >> w;
    sk.init(n);
    while(w--) {
        char op; cin >> op;
        if(op == 'x') {
            int x, k; cin >> x >> k;
            sk.modify(x, k);
        } else {
            int x, y; cin >> x >> y;
            cout << sk.query(x, y) << endl;
        }
    }
    return 0;
}