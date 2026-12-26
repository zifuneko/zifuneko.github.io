
#include<bits/stdc++.h>
#define int long long
using namespace std;

#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
constexpr int N = 1e6 + 5;
int siz[N], son[N], fa[N], dep[N], dfn[N], top[N], w[N], val[N], tim = 0;
int n, q, root;
vector<int> edge[N];

struct Node { int lcol, rcol, num; };
struct Seg_ment {
    Node s[N << 2]; int tag[N << 2];
    void pushup(int u) {
        s[u].lcol = s[ls(u)].lcol;
        s[u].rcol = s[rs(u)].rcol;
        s[u].num = s[ls(u)].num + s[rs(u)].num - (s[ls(u)].rcol == s[rs(u)].lcol);
    }
    void pushdown(int u) {
        if(tag[u] == -1) return;
        s[ls(u)].num = s[rs(u)].num = 1;
        s[ls(u)].lcol = s[ls(u)].rcol = s[rs(u)].lcol = s[rs(u)].rcol = tag[u],
        tag[ls(u)] = tag[rs(u)] = tag[u];
        tag[u] = -1;
    }
    void update(int u, int l, int r, int ql, int qr, int k) {
        if(l >= ql && r <= qr) {s[u].lcol = s[u].rcol = k, s[u].num = 1, tag[u] = k; return; }
        pushdown(u);
        if(ql <= mid) update(ls(u), l, mid, ql, qr, k);
        if(mid < qr) update(rs(u), mid + 1, r, ql, qr, k);
        pushup(u);
    }
    Node query(int u, int l, int r, int ql, int qr) {
        if(ql <= l && r <= qr) return s[u];
        pushdown(u);
        int m = (l + r) >> 1;
        if(qr <= m) return query(ls(u), l, m, ql, qr);
        if(ql >  m) return query(rs(u), m+1, r, ql, qr);
        Node L = query(ls(u), l, m, ql, qr);
        Node R = query(rs(u), m+1, r, ql, qr);
        Node res;
        res.lcol = L.lcol; res.rcol = R.rcol;
        res.num = L.num + R.num;
        if(L.rcol == R.lcol) res.num--;
        return res;
    }
    int query_col(int u, int l, int r, int x) {
        if(l == r) return s[u].lcol;
        if(x <= mid) return query_col(ls(u), l, mid, x);
        else return query_col(rs(u), mid + 1, r, x);
    }
    void build(int u, int l, int r) {
        tag[u] = -1;
        if(l == r) { s[u].lcol = s[u].rcol = w[l]; s[u].num = 1; return; }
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

void upd_chain(int x, int y, int k) {
    while(top[x] != top[y]) {
        if(dep[top[x]] < dep[top[y]]) swap(x, y);
        sk.update(1, 1, n, dfn[top[x]], dfn[x], k);
        x = fa[top[x]];
    } if(dep[x] > dep[y]) swap(x, y);
    sk.update(1, 1, n, dfn[x], dfn[y], k);
}

// int qry_chain(int x, int y) {
//     int res = 0;
//     while(top[x] != top[y]) {
//         if(dep[top[x]] < dep[top[y]]) swap(x, y);
//         res += sk.query(1, 1, n, dfn[top[x]], dfn[x]).num;
//         if(sk.query_col(1, 1, n, dfn[top[x]]) == sk.query_col(1, 1, n, dfn[fa[top[x]]])) res--;
//         x = fa[top[x]];
//     } if(dep[x] > dep[y]) swap(x, y);
//     res += sk.query(1, 1, n, dfn[x], dfn[y]).num;
//     return res;
// }
int qry_chain(int x, int y) {
    int ans = 0;
    int lc = -1, rc = -1;
    while(top[x] != top[y]) {
        if(dep[top[x]] < dep[top[y]]) {
            Node t = sk.query(1, 1, n, dfn[top[y]], dfn[y]);
            ans += t.num;
            if(t.rcol == rc) ans--;
            rc = t.lcol;
            y = fa[top[y]];
        } else {
            Node t = sk.query(1, 1, n, dfn[top[x]], dfn[x]);
            ans += t.num;
            if(t.rcol == lc) ans--;
            lc = t.lcol;
            x = fa[top[x]];
        }
    }
    Node t;
    if(dep[x] <= dep[y]) {
        t = sk.query(1, 1, n, dfn[x], dfn[y]);
        ans += t.num;
        if(t.lcol == lc) ans--; 
        if(t.rcol == rc) ans--;
    } else {
        t = sk.query(1, 1, n, dfn[y], dfn[x]);
        ans += t.num;
        if(t.lcol == rc) ans--; 
        if(t.rcol == lc) ans--; 
    }
    return ans;
}

signed main() {
    ios::sync_with_stdio(false);

    cin >> n >> q;
    for (int i = 1; i <= n; ++i) cin >> val[i];
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }
    dfs1(1, 0);
    dfs2(1, 0);
    sk.build(1, 1, n);

    while (q--) {
        char op; int x, y, z;
        cin >> op;
        if (op == 'C') cin >> x >> y >> z, upd_chain(x, y, z);
        else if (op == 'Q') cin >> x >> y, cout << qry_chain(x, y) << endl;
    }
    return 0;
}