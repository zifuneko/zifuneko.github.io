#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e6 + 5;
struct Qry { int l, r, id; } qry[N];
int n, q, a[N], c[N], ans[N], g[N];

void modify(int x, int k) { for(; x <= n; x += x&-x) c[x] += k; }
int query(int x) { int res = 0; while(x) res += c[x], x -= x&-x; return res; }
signed main() {
    cin.tie(0)->ios::sync_with_stdio(false);
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];  
    cin >> q;
    for(int i = 1; i <= q; i++) {
        int l, r; cin >> l >> r;
        qry[i] = {l, r, i};
    }
    sort(qry + 1, qry + q + 1, [](Qry a, Qry b) { return a.r < b.r; });
    int x = 0;
    for(int i = 1; i <= q; i++) {
        while(x < qry[i].r) {
            x++;
            if(g[a[x]]) modify(g[a[x]], -1);
            g[a[x]] = x;
            modify(g[a[x]], 1);
        }
        ans[qry[i].id] = query(qry[i].r) - query(qry[i].l - 1);
    }
    for(int i = 1; i <= q; i++) cout << ans[i] << "\n";

    return 0;
}