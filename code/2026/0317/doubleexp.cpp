#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAX = 1e5+5;
#define lson(x) (x << 1)
#define rson(x) (x << 1 | 1)
#define mid ((l + r) >> 1)

int n, q, MOD, val[MAX];
struct Segment_tree
{
    int l, r;
    long long val, add, mul;
}
tree[MAX << 2];

inline bool out(int u, int l, int r) {if(tree[u].l > r || tree[u].r < l) return 1; return 0;}
inline bool in(int u, int l, int r) {if(tree[u].l >= l && tree[u].r <= r) return 1; return 0;}

inline void pushup(int u)
{
    if(tree[u].l == tree[u].r) return;
    tree[u].val = (tree[lson(u)].val + tree[rson(u)].val) % MOD;
}

inline void maketag(int u, int ad, int ti)
{
    tree[u].val = (tree[u].val * ti + (tree[u].r - tree[u].l + 1) * ad) % MOD;
    if(tree[u].l < tree[u].r)
    {
        tree[u].mul = (tree[u].mul * ti) % MOD;
        tree[u].add = (tree[u].add * ti + ad) % MOD;
    }
}

inline void pushdown(int u)
{
    if(tree[u].add == 0 && tree[u].mul == 1) return;
    maketag(lson(u), tree[u].add, tree[u].mul);
    maketag(rson(u), tree[u].add, tree[u].mul);
    tree[u].add = 0; tree[u].mul = 1;
}

long long query(int u, int l, int r)
{
    if(out(u, l ,r)) return 0;
    if(in(u, l ,r)) return tree[u].val;
    pushdown(u);
    return (query(lson(u), l, r) + query(rson(u), l, r)) % MOD;
}

void modify(int u, int l, int r, int x, int op)
{
    if(out(u, l, r)) return;
    if(in(u, l, r))
    {
        if(op == 1) maketag(u, 0, x);
        else maketag(u, x, 1);
    }
    else
    {
        pushdown(u);
        modify(lson(u), l, r, x, op);
        modify(rson(u), l, r, x, op);
        pushup(u);
    }
}

void build(int u, int l, int r)
{
    tree[u].l = l;
    tree[u].r = r;
    tree[u].mul = 1;
    if(l == r) {tree[u].val = val[l] % MOD; return;}

    build(lson(u), l, mid);
    build(rson(u), mid+1, r);
    pushup(u);
}

signed main()
{
    cin >> n >> MOD;
    for(int i=1; i<=n; i++) cin >> val[i];
    build(1, 1, n);
    
    cin >> q;
    while(q--)
    {
        int x, y, op, k;
        cin >> op;
        if(op == 1 || op == 2) {cin >> x >> y >> k; modify(1, x, y, k%MOD, op);}
        else {cin >> x >> y; cout << query(1, x, y) << endl;}
    }

    return 0;
}