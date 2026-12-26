#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5+5;
#define lson(x) (x << 1)
#define rson(x) (x << 1 | 1)
#define mid ((l + r) >> 1)

int n, m, val[MAX];
struct Segment_tree
{
    int l, r;
    long long val, tag;
} tree[MAX << 2];

inline bool out(int u, int l, int r) {if(tree[u].l > r || tree[u].r < l) return 1; return 0;}
inline bool in(int u, int l, int r) {if(tree[u].l >= l && tree[u].r <= r) return 1; return 0;}

inline void pushup(int u)
{
    if(tree[u].l == tree[u].r) return;
    tree[u].val = tree[lson(u)].val + tree[rson(u)].val;
}

inline void maketag(int u, int x)
{
    if(tree[u].l < tree[u].r) tree[u].tag += x;
    tree[u].val += (tree[u].r - tree[u].l + 1) * x;
}

inline void pushdown(int u)
{
    if(tree[u].tag == 0) return;
    maketag(lson(u), tree[u].tag);
    maketag(rson(u), tree[u].tag);
    tree[u].tag = 0;
}

long long query(int u, int l, int r)
{
    if(out(u, l ,r)) return 0;
    if(in(u, l ,r)) return tree[u].val;
    pushdown(u);
    return query(lson(u), l, r) + query(rson(u), l, r);
}

void modify(int u, int l, int r, int x)
{
    if(out(u, l, r)) return;
    if(in(u, l, r)) maketag(u, x);
    else
    {
        pushdown(u);
        modify(lson(u), l, r, x);
        modify(rson(u), l, r, x);
        pushup(u);
    }
}

void build(int u, int l, int r)
{
    tree[u].l = l;
    tree[u].r = r;
    if(l == r) {tree[u].val = val[l]; return;}

    build(lson(u), l, mid);
    build(rson(u), mid+1, r);
    pushup(u);
}

signed main()
{
    cin >> n >> m;
    for(int i=1; i<=n; i++) cin >> val[i];
    build(1, 1, n);

    while(m--)
    {
        int x, y, op, k;
        cin >> op;
        if(op == 1) {cin >> x >> y >> k; modify(1, x, y, k);}
        else {cin >> x >> y; cout << query(1, x, y) << endl;}
    }

    return 0;
}