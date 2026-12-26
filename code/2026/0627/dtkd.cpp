
#include<bits/stdc++.h>
#define int long long
using namespace std;
#define N 1000100
#define mid ((l + r) >> 1)

int n, q, val[N];
struct Seg_tree {
    int cnt = 1, node[N << 3], tag[N << 3], ls[N << 3], rs[N << 3];
    void pushup(int u) { node[u] = node[ls[u]] + node[rs[u]]; }
    void maketag(int u, int l, int r, int x) {
        tag[u] += x;
        node[u] += (r - l + 1) * x;
    }
    void pushdown(int u, int l, int r) {
        if(l == r) return;
        if(ls[u] == 0) ls[u] = ++cnt, node[cnt] = (l + mid) * (mid - l + 1) / 2;
        if(rs[u] == 0) rs[u] = ++cnt, node[cnt] = (mid + 1 + r) * (r - mid) / 2;
        if(tag[u] == 0) return;
        maketag(ls[u], l, mid, tag[u]);
        maketag(rs[u], mid + 1, r, tag[u]);
        tag[u] = 0;
    }
    int query(int u, int l, int r, int ql, int qr) {
        if (l >= ql && r <= qr) return node[u];
        pushdown(u, l, r);
        int res = 0;
        if (ql <= mid) res += query(ls[u], l, mid, ql, qr);
        if (qr > mid) res += query(rs[u], mid + 1, r, ql, qr);
        return res;
    }
    void modify(int u, int l, int r, int ql, int qr, int val) {
        if (l >= ql && r <= qr) return maketag(u, l, r, val);
        pushdown(u, l, r);
        if (ql <= mid) modify(ls[u], l, mid, ql, qr, val);
        if (mid < qr) modify(rs[u], mid + 1, r, ql, qr, val);
        pushup(u);
    }
} sk;

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> q;
    sk.node[1] = n * (n + 1) / 2;
    int l, r, x, op;
    while(q--) {
        cin >> op;
        if (op == 1) cin >> l >> r >> x, sk.modify(1, 1, n, l, r, x);
        else cin >> l >> r, cout << sk.query(1, 1, n, l, r) << "\n";
    }
    return 0;
}

