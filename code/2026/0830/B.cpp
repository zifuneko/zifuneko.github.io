#include<bits/stdc++.h>
using namespace std;
using ll = long long;
#define mid ((l + r) >> 1)

// dp[i][0/1] 表示使用第 i 个数字所得到的最长字序列。
const int N = 5e5 + 5;
const ll M = 1e17;
ll a[N], dp[N];

struct Segment {
    int cnt = 1, lson[N * 60], rson[N * 60];
    long long node[N * 60];
    int ls(int x) { return lson[x] ? lson[x] : lson[x] = ++cnt; }
    int rs(int x) { return rson[x] ? rson[x] : rson[x] = ++cnt; }
    void pushup(int x) { 
        ll res = 0;
        if(lson[x]) res = max(res, node[ls(x)]);
        if(rson[x]) res = max(res, node[rs(x)]);
        node[x] = res;
    }
    void modify(int u, ll l, ll r, ll pos, ll val) {
        if(l == r) { node[u] = max(node[u], val); return; }
        if(pos <= mid) modify(ls(u), l, mid, pos, val);
        else modify(rs(u), mid + 1, r, pos, val);
        pushup(u);
    }
    long long query(int u, ll l, ll r, ll ql, ll qr) {
        if(qr < l || r < ql) return 0;
        if(l >= ql && r <= qr) return node[u];
        ll res = 0;
        if(mid >= ql && lson[u]) res = max(res, query(ls(u), l, mid, ql, qr));
        if(qr > mid && rson[u]) res = max(res, query(rs(u), mid + 1, r, ql, qr)); 
        return res;
    }
} sk;

signed main() {
    freopen("sequence.in", "r", stdin);
    freopen("sequence.out", "w", stdout);
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    long long n, l, r;
    cin >> n >> l >> r;
    for(int i = 1; i <= n; i++) cin >> a[i];
    dp[1] = 1; sk.modify(1, 1, M, a[1], 1);
    for(int i = 2; i <= n; i++) {
        dp[i] = sk.query(1, 1, M, l - a[i], r - a[i]) + 1;
        sk.modify(1, 1, M, a[i], dp[i]);
    }
    cout << *max_element(dp + 1, dp + n + 1);
    return 0;
}