
#include<bits/stdc++.h>
using namespace std;

#define int long long
const int MAX = 1e5+5;
int n, m, val[MAX];
struct Seg_tree
{
    int l, r;
    long long tag, val;
} d[MAX << 2];

inline int ls(int x) {return x << 1;}
inline int rs(int x) {return x << 1 | 1;}
inline bool in(int u, int l, int r) {if(d[u].l >= l && d[u].r <= r) return 1; return 0;}
inline bool out(int u, int l, int r) {if(d[u].l > r || d[u].r < l) return 1; return 0;}
inline void pushup(int u) {if(d[u].l != d[u].r) d[u].val = d[ls(u)].val + d[rs(u)].val;}
inline void pushdown(int u)
{
    if(d[u].l == d[u].r) return;
    if(d[u].tag)
    {
        d[ls(u)].tag += d[u].tag;
        d[ls(u)].val += (d[ls(u)].r - d[ls(u)].l + 1) * d[u].tag;
        d[rs(u)].tag += d[u].tag;
        d[rs(u)].val += (d[rs(u)].r - d[rs(u)].l + 1) * d[u].tag;
        d[u].tag = 0;
    }
}

void modify(int u, int l, int r, int x)
{
    if(out(u, l, r)) return;
    if(in(u, l, r)) d[u].tag += x, d[u].val += (d[u].r - d[u].l + 1) * x;
    else
    {
        pushdown(u);
        modify(ls(u), l, r, x);
        modify(rs(u), l, r, x);
        pushup(u);
   }
}

int query(int u, int l, int r)
{
    if(out(u, l, r)) return 0;
    if(in(u, l, r)) return d[u].val;
    pushdown(u);
    return query(ls(u), l, r) + query(rs(u), l, r);
}

void build(int u, int l, int r)
{
    d[u].l = l;
    d[u].r = r;
    if(l == r) {d[u].val = val[l]; return;}

    int mid = (l + r) >> 1;
    build(ls(u), l, mid);
    build(rs(u), mid+1, r);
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