#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int n,q,root,mod,x,y,z,op,val[N],siz[N],son[N],fa[N],dep[N],dfn[N],top[N],w[N],tim;
vector<int> edge[N];
struct Seg_tree
{
    int node[N << 2],lazy[N << 2],len[N << 2];
    void pushup(int now)
    {
        node[now] = (node[ls(now)] + node[rs(now)]) % mod;
    }
    void pushdown(int now)
    {
        if(lazy[now] != 0) {
            (lazy[ls(now)] += lazy[now]) %= mod;
            (node[ls(now)] += lazy[now] * len[ls(now)]) %= mod;
            (lazy[rs(now)] += lazy[now]) %= mod;
            (node[rs(now)] += lazy[now] * len[rs(now)]) %= mod;
            lazy[now] = 0;
        }
    }
    void build(int now,int l,int r)
    {
        lazy[now] = 0;
        if(l == r) {node[now] = w[l];len[now] = 1;return;}
        build(ls(now),l,mid);
        build(rs(now),mid + 1,r);
        pushup(now);
        len[now] = len[ls(now)] + len[rs(now)];
    }
    int query(int now,int l,int r,int ql,int qr)
    {
        if(ql <= l && r <= qr) return node[now];
        pushdown(now);

        int res = 0;
        if(ql <= mid) (res += query(ls(now),l,mid,ql,qr)) %= mod;
        if(mid < qr) (res += query(rs(now),mid + 1,r,ql,qr)) %= mod;
        return res;
    }
    void modify(int now,int l,int r,int ql,int qr,int val)
    {
        if(ql <= l && r <= qr) {
            (node[now] += val * (r - l + 1)) %= mod;
            (lazy[now] += val) %= mod;
            return;
        }
        pushdown(now);

        if(ql <= mid) modify(ls(now),l,mid,ql,qr,val);
        if(mid < qr) modify(rs(now),mid + 1,r,ql,qr,val);
        pushup(now);
    }
} sk;
void dfs1(int u,int pre)
{
    siz[u] = 1;
    son[u] = 0;
    fa[u] = pre;
    dep[u] = dep[pre] + 1;
    for(auto v : edge[u])
        if(v != pre) {
            dfs1(v,u);
            siz[u] += siz[v];
            if(siz[v] > siz[son[u]]) son[u] = v;
        }
}
void dfs2(int u,int tp)
{
    dfn[u] = ++tim;
    top[u] = tp;
    w[tim] = val[u];
    if(son[u] > 0) dfs2(son[u],tp);
    for(auto v : edge[u])
        if(v != son[u] && v != fa[u]) dfs2(v,v);
}
void upd_node(int u,int w) {sk.modify(1,1,n,dfn[u],dfn[u] + siz[u] - 1,w);}
int qry_node(int u) {return sk.query(1,1,n,dfn[u],dfn[u] + siz[u] - 1);}
void upd_chain(int x,int y,int w)
{
    w %= mod;
    while(top[x] != top[y]) {
        if(dep[top[x]] < dep[top[y]]) swap(x,y);
        sk.modify(1,1,n,dfn[top[x]],dfn[x],w);
        x = fa[top[x]];
    }
    if(dep[x] > dep[y]) swap(x,y);
    sk.modify(1,1,n,dfn[x],dfn[y],w);
}
int qry_chain(int x,int y)
{
    int res = 0;
    while(top[x] != top[y]) {
        if(dep[top[x]] < dep[top[y]]) swap(x,y);
        (res += sk.query(1,1,n,dfn[top[x]],dfn[x])) %= mod;
        x = fa[top[x]];
    }
    if(dep[x] > dep[y]) swap(x,y);
    (res += sk.query(1,1,n,dfn[x],dfn[y])) %= mod;
    return res;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin >> n >> q >> root >> mod;
    for (int i = 1; i <= n; ++i)
        cin >> val[i], val[i] %= mod;
    for (int i = 1; i < n; ++i)
    {
        cin >> x >> y;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }

    dfs1(root, 0);
    dfs2(root, 0);
    sk.build(1, 1, n);

    while (q--)
    {
        cin >> op;
        if (op == 1)
            cin >> x >> y >> z, upd_chain(x, y, z % mod);
        else if (op == 2)
            cin >> x >> y, cout << qry_chain(x, y) << endl;
        else if (op == 3)
            cin >> x >> z, upd_node(x, z % mod);
        else
            cin >> x, cout << qry_node(x) << endl;
    }

    return 0;
}