
#include <bits/stdc++.h>
using namespace std;
#define int long long

#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
const int N = 1e5 + 5;
int n, b, val[N], res[N], cnt = 0;
struct Snow { int s, d, id; } f[2 * N];
struct Node { int sum, lmax, rmax, ans, len; };
struct Segment {
    Node node[N << 2];
    void pushup(Node &u, Node l, Node r) {
        u.sum = l.sum + r.sum;
        u.lmax = (l.sum == l.len) ? l.sum + r.lmax : l.lmax;
        u.rmax = (r.sum == r.len) ? r.sum + l.rmax : r.rmax;
        u.ans = max({l.ans, r.ans, l.rmax + r.lmax});
    }
    void build(int u, int l, int r) {
        node[u].len = r - l + 1;
        if(l == r) { node[u].sum = node[u].lmax = node[u].rmax = node[u].ans = val[l]; return; }
        build(ls(u), l, mid);
        build(rs(u), mid + 1, r);
        pushup(node[u], node[ls(u)], node[rs(u)]);
    }
    void modify(int u, int l, int r, int pos) {
        if(l == r) { node[u].sum = node[u].lmax = node[u].rmax = node[u].ans = val[l] = 1; return; }
        if(pos <= mid) modify(ls(u), l, mid, pos);
        if(pos > mid) modify(rs(u), mid + 1, r, pos);
        pushup(node[u], node[ls(u)], node[rs(u)]);
    }
} sk;

signed main() {
    cin >> n >> b;
    for(int i = 1; i <= n; i++) ++cnt, cin >> f[cnt].s, f[cnt].d = i;
    for(int i = 1; i <= b; i++) ++cnt, cin >> f[cnt].s >> f[cnt].d, f[cnt].id = i;
    sort(f + 1, f + cnt + 1, [](Snow x, Snow y) { 
        if(x.s != y.s) return x.s > y.s;
        return x.id > y.id;
    });
    sk.build(1, 1, n);
    for(int i = 1; i <= cnt; i++) {
        if(f[i].id) res[f[i].id] = (sk.node[1].ans < f[i].d) ? 1 : 0;
        else sk.modify(1, 1, n, f[i].d);
    }
    for(int i = 1; i <= b; i++) cout << res[i] << endl;
    return 0;
}