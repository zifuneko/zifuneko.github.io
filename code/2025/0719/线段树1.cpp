#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5+5;
#define lson(x) (x << 1)
#define rson(x) (x << 1 | 1)
#define mid ((l + r) >> 1)

int n, m, val[MAX];
struct Seg_tree
{
    int tree[MAX * 4], tag[MAX * 4];
    void pushup(int u) {tree[u] = tree[lson(u)] + tree[rson(u)];}
    void maketag(int u, in x) {if(tree[u].l < tree[u]
    void build(int u, int l, int r)
    {
        if(l == r) {tree[u] = val[l]; return;}
        build(lson(u), l, mid);
        build(rson(u), mid+1, r);
        pushup(u);
    }

    int query(int u, int l, int r, int ql, int qr)
    {
        if(ql <= l && r <= qr) return tree[u];
        if(qr <= mid) return query(lson(u), l, mid, ql, qr);
        if(ql > mid) return query(rson(u), mid+1, r, ql, qr);
        return query(lson(u), l, mid, ql, qr) + query(rson(u), mid+1, r, ql, qr);
    }

    void modify(int u, int l, int r, int pos, int val)
    {
        if(l == r) {tree[u] = val; return;}
        if(pos <= mid) modify(lson(u), l, mid, pos, val);
        if(mid < pos) modify(rson(u), mid+1, r, pos, val);
        pushup(u);
    }
} sk;

signed main()
{
    cin >> n >> m;
    for(int i=1; i<=n; i++) cin >> val[i];
    sk.build(1, 1, n);

    while(m--)
    {
        int l, r, op, x, pos;
        cin >> op;
        if(op == 1) {cin >> pos >> x; sk.modify(1, 1, n, pos, x);}
        else {cin >> l >> r; cout << sk.query(1, 1, n, l, r-1) << endl;}
    }

    return 0;
}
