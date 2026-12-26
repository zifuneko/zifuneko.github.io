
#include<bits/stdc++.h>
using namespace std;
#define mid ((l + r) >> 1)
#define ls(u) (u << 1)
#define rs(u) (u << 1 | 1)

const int N = 1e6 + 5;
int n, q, val[N], w[N], siz[N], fa[N], dep[N], son[N], dfn[N], top[N], tim = 0;
struct Edge { int v, w; };
vector<Edge> G[N];
struct ed { int u, v, w; } e[N];
struct Node { int w, max, min, tag; };
struct Segment {
    Node s[N << 2];
    void pushup(int u) { 
        s[u].w = s[ls(u)].w + s[rs(u)].w;
        s[u].max = max(s[ls(u)].max, s[rs(u)].max);
        s[u].min = min(s[ls(u)].min, s[rs(u)].min);
    }
    void maketag(int u) {
        pair<int, int> t = {s[u].max, s[u].min};
        s[u].max = -t.second;
        s[u].min = -t.first;
        s[u].w = -s[u].w;
    }
    void pushdown(int u) {
        if(s[u].tag == 0) return;
        maketag(ls(u)); maketag(rs(u));
        s[ls(u)].tag ^= 1;
        s[rs(u)].tag ^= 1;
        s[u].tag = 0;
    }
    int query_max(int u, int l, int r, int ql, int qr) {
        if(ql <= l && r <= qr) return s[u].max;
        int res = -1001;
        pushdown(u);
        if(ql <= mid) res = max(res, query_max(ls(u), l, mid, ql, qr));
        if(mid < qr) res = max(res, query_max(rs(u), mid + 1, r, ql, qr));
        return res;
    }
    int query_min(int u, int l, int r, int ql, int qr) {
        if(ql <= l && r <= qr) return s[u].min;
        int res = 1001;
        pushdown(u);
        if(ql <= mid) res = min(res, query_min(ls(u), l, mid, ql, qr));
        if(mid < qr) res = min(res, query_min(rs(u), mid + 1, r, ql, qr));
        return res;
    }
    int query(int u, int l, int r, int ql, int qr) {
        if(ql <= l && r <= qr) return s[u].w;
        int res = 0;
        pushdown(u);
        if(ql <= mid) res += query(ls(u), l, mid, ql, qr);
        if(mid < qr) res += query(rs(u), mid + 1, r, ql, qr);
        return res;
    }
    void update(int u, int l, int r, int k, int x) {
        if(l == r) { s[u].min = s[u].max = s[u].w = x; return; }
        pushdown(u);
        if(k <= mid) update(ls(u), l, mid, k, x);
        else update(rs(u), mid + 1, r, k, x);
        pushup(u);
    }
    void modify(int u, int l, int r, int ql, int qr) {
        if(ql <= l && r <= qr) { maketag(u), s[u].tag = !s[u].tag; return; }
        pushdown(u);
        if(ql <= mid) modify(ls(u), l, mid, ql, qr);
        if(mid < qr) modify(rs(u), mid + 1, r, ql, qr);
        pushup(u);
    }
    void build(int u, int l, int r) {
        s[u].max = -1001;
        s[u].min = 1001;
        if(l == r) { s[u] = {w[l], w[l], w[l], 0}; return; }
        build(ls(u), l, mid);
        build(rs(u), mid + 1, r);
        pushup(u);
    }
} sk;

void dfs1(int u, int pre) {
    siz[u] = 1; 
    dep[u] = dep[pre] + 1;
    fa[u] = pre;
    for(auto [v, w] : G[u]) if(v != pre) {
        dfs1(v, u); siz[u] += siz[v];
        if(siz[son[u]] < siz[v]) son[u] = v;
    }
}

void dfs2(int u, int pre, int tp) {
    dfn[u] = ++tim;
    top[u] = tp;
    if(son[u]) dfs2(son[u], u, tp);
    for(auto [v, x] : G[u]) if(v != pre) {
        if(v == son[u]) w[dfn[v]] = x;
        else dfs2(v, u, v), w[dfn[v]] = x;
    } 
}

void upd_chain(int x, int y) {
    while(top[x] != top[y]) {
        if(dep[top[x]] < dep[top[y]]) swap(x, y);
        sk.modify(1, 1, n, dfn[top[x]], dfn[x]);
        x = fa[top[x]];
    } if(dep[x] > dep[y]) swap(x, y);
    sk.modify(1, 1, n, dfn[x] + 1, dfn[y]);
}

int qry_max(int x, int y) {
    int res = -1001;
    while(top[x] != top[y]) {
        if(dep[top[x]] < dep[top[y]]) swap(x, y);
        res = max(res, sk.query_max(1, 1, n, dfn[top[x]], dfn[x]));
        x = fa[top[x]];
    } if(dep[x] > dep[y]) swap(x, y);
    res = max(res, sk.query_max(1, 1, n, dfn[x] + 1, dfn[y]));
    return res;
}

int qry_min(int x, int y) {
    int res = 1001;
    while(top[x] != top[y]) {
        if(dep[top[x]] < dep[top[y]]) swap(x, y);
        res = min(res, sk.query_min(1, 1, n, dfn[top[x]], dfn[x]));
        x = fa[top[x]];
    } if(dep[x] > dep[y]) swap(x, y);
    res = min(res, sk.query_min(1, 1, n, dfn[x] + 1, dfn[y]));
    return res;
}

int qry(int x, int y) {
    int res = 0;
    while(top[x] != top[y]) {
        if(dep[top[x]] < dep[top[y]]) swap(x, y);
        res += sk.query(1, 1, n, dfn[top[x]], dfn[x]);
        x = fa[top[x]];
    } if(dep[x] > dep[y]) swap(x, y);
    res += sk.query(1, 1, n, dfn[x] + 1, dfn[y]);   
    return res;
}

int main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n;
    for(int i = 1; i < n; i++) {
        cin >> e[i].u >> e[i].v >> e[i].w;
        G[e[i].u].push_back({e[i].v, e[i].w});
        G[e[i].v].push_back({e[i].u, e[i].w});
    }
    dfs1(0, 0);
    dfs2(0, 0, 0);
    sk.build(1, 1, n);
    int x, y;
    cin >> q;
    while(q--) {
        char op; cin >> op;
        if(op == 'C') cin >> x >> y, sk.update(1, 1, n, dfn[(dep[e[x].u] > dep[e[x].v] ? e[x].u : e[x].v)], y);
        else if(op == 'N') cin >> x >> y, upd_chain(x, y);
        else if(op == 'S') cin >> op >> op >> x >> y, cout << qry(x, y) << '\n';
        else if(op == 'M') {
            cin >> op;
            if(op == 'A') cin >> op >> x >> y, cout << qry_max(x, y) << '\n';
            else cin >> op >> x >> y, cout << qry_min(x, y) << '\n';
        }
    }
    return 0;
}