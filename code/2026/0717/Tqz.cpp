#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e7 + 5;
#define mid ((l + r) >> 1)
#define lim 1000000010
struct Segment_tree {
    int num[N], lson[N], rson[N], cnt = 1;
    inline int ls(int u) { return (lson[u] ? lson[u] : lson[u] = ++cnt); }
    inline int rs(int u) { return (rson[u] ? rson[u] : rson[u] = ++cnt); }
    void pushup(int u) { num[u] = num[ls(u)] + num[rs(u)]; }
    void modify(int u, int l, int r, int pos, int val) {
        if(l == r) { num[u] += val; return; }
        if(pos <= mid) modify(ls(u), l, mid, pos, val);
        if(pos > mid) modify(rs(u), mid + 1, r, pos, val);
        pushup(u);
    }
    int query(int u, int l, int r, int val) {
        if(l == r) return num[u];
        if(val <= mid) return query(ls(u), l, mid, val);
        if(val > mid) return num[ls(u)] + query(rs(u), mid + 1, r, val);
    }
    int query(int l, int r) { return query(1, -lim, lim, r) - query(1, -lim, lim, l - 1); }
} sk;

signed main() {
    ios::sync_with_stdio(false);

    int q; cin >> q;
    while (q--) {
        int op; cin >> op;
        if(op == 1) {
            int x; cin >> x;
            sk.modify(1, -lim, lim, x, 1);
        } else if(op == 2) {
            int x; cin >> x;
            sk.modify(1, -lim, lim, x, -1);
        } else {
            int l, r; cin >> l >> r;
            cout << sk.query(l, r) << endl;
        }
    }
    return 0;
}
