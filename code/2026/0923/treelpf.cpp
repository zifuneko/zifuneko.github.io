
#include<bits/stdc++.h>
#define int long long
using namespace std;

#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
constexpr int N = 1e6 + 5;
int siz[N], son[N], fa[N], dep[N], dfn[N], top[N], w[N], val[N], tim = 0;
int n, q, root, mod;
vector<int> edge[N];

struct Segment {
    int s[N << 2], tag[N << 2];
    void pushup(int u) { s[u] = (s[ls(u)] + s[rs(u)]) % mod; }
    void pushdown(int u, int l, int r) {
        if(!tag[u]) return;
        (tag[ls(u)] += tag[u]) %= mod, (s[ls(u)] += (mid - l + 1) * tag[u]) %= mod;
        (tag[rs(u)] += tag[u]) %= mod, (s[rs(u)] += (r - mid) * tag[u]) %= mod;
        tag[u] = 0;
    }
    int query(int u, int l, int r, int ql, int qr) {
        if(ql <= l && qr >= r) return s[u];
        if(l > qr || r < ql) return 0;
        int res = 0;
        pushdown(u, l, r);
        if(ql <= mid) (res += query(ls(u), l, mid, ql, qr)) %= mod;
        if(mid < qr) (res += query(rs(u), mid + 1, r, ql, qr)) %= mod;
        return res % mod;
    }
    void modify(int u, int l, int r, int ql, int qr, int k) {
        if(ql <= l && qr >= r) { (s[u] += (r - l + 1) * k) %= mod, (tag[u] += k) %= mod; return; }
        pushdown(u, l, r);
        if(ql <= mid) modify(ls(u), l, mid, ql, qr, k);
        if(mid < qr) modify(rs(u), mid + 1, r, ql, qr, k);
        pushup(u);
    }
    void build(int u, int l, int r) {
        if(l == r) { s[u] = w[l]; return; }
        build(ls(u), l, mid);
        build(rs(u), mid + 1, r);
        pushup(u);
    }
} sk;

void dfs1(int u, int pre) {
    siz[u] = 1; fa[u] = pre; dep[u] = dep[pre] + 1;
    for(int v : edge[u]) if(v != pre) {
        dfs1(v, u); siz[u] += siz[v];
        if(siz[v] > siz[son[u]]) son[u] = v;
    }
}
void dfs2(int u, int tp) {
    dfn[u] = ++tim; top[u] = tp; w[tim] = val[u];
    if(son[u]) dfs2(son[u], tp);
    for(int v : edge[u])
        if(v != son[u] && v != fa[u]) dfs2(v, v);
}
void upd_node(int u, int w) { sk.modify(1, 1, n, dfn[u], dfn[u] + siz[u] - 1, w); }
int qry_node(int u) { return sk.query(1, 1, n, dfn[u], dfn[u] + siz[u] - 1); }
void upd_chain(int x, int y, int w) {
    w %= mod;
    while(top[x] != top[y]) {
        if(dep[top[x]] < dep[top[y]]) swap(x, y);
        sk.modify(1, 1, n, dfn[top[x]], dfn[x], w);
        x = fa[top[x]];
    } if(dep[x] > dep[y]) swap(x, y);
    sk.modify(1, 1, n, dfn[x], dfn[y], w);
}
int qry_chain(int x, int y) {
    int res = 0;
    while(top[x] != top[y]) {
        if(dep[top[x]] < dep[top[y]]) swap(x, y);
        (res += sk.query(1, 1, n, dfn[top[x]], dfn[x])) %= mod;
        x = fa[top[x]];
    } if(dep[x] > dep[y]) swap(x, y);
    (res += sk.query(1, 1, n, dfn[x], dfn[y])) %= mod;
    return res;
}

signed main() {
    ios::sync_with_stdio(false);

    cin >> n >> q >> root >> mod;
    for (int i = 1; i <= n; ++i)
        cin >> val[i], val[i] %= mod;
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }
    dfs1(root, 0);
    dfs2(root, 0);
    sk.build(1, 1, n);

    while (q--) {
        int op, x, y, z;
        cin >> op;
        if (op == 1) cin >> x >> y >> z, upd_chain(x, y, z % mod);
        else if (op == 2) cin >> x >> y, cout << qry_chain(x, y) << endl;
        else if (op == 3) cin >> x >> z, upd_node(x, z % mod);
        else cin >> x, cout << qry_node(x) << endl;
    }
    return 0;
}