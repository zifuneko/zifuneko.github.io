
#include<bits/stdc++.h>
using namespace std;
#define mid ((l + r) >> 1)
#define ls(u) (u << 1)
#define rs(u) (u << 1 | 1)

const int N = 1e6 + 5;
int n, q, val[N], w[N], siz[N], fa[N], dep[N], son[N], dfn[N], top[N], tim = 0;
vector<int> G[N];
struct Segment {
    pair<int, int> s[N << 2];
    void pushup(int u) { s[u] = max(s[ls(u)], s[rs(u)]); }
    pair<int, int> query(int u, int l, int r, int ql, int qr) {
        if(ql <= l && r <= qr) return s[u];
        pair<int, int> res = {0, 0};
        if(ql <= mid) res = max(res, query(ls(u), l, mid, ql, qr));
        if(qr > mid) res = max(res, query(rs(u), mid + 1, r, ql, qr));
        return res;
    }
    void modify(int u, int l, int r, int pos, int x) {
        if(l == r) { s[u] = {dep[x], x}; return; }
        if(pos <= mid) modify(ls(u), l, mid, pos, x);
        else modify(rs(u), mid + 1, r, pos, x);
        pushup(u);
    }
} sk;

void dfs1(int u, int pre) {
    siz[u] = 1; 
    dep[u] = dep[pre] + 1;
    fa[u] = pre;
    for(auto v : G[u]) if(v != pre) {
        dfs1(v, u); siz[u] += siz[v];
        if(siz[son[u]] < siz[v]) son[u] = v;
    }
}

void dfs2(int u, int pre, int tp) {
    dfn[u] = ++tim;
    top[u] = tp;
    if(son[u]) dfs2(son[u], u, tp);
    for(auto v : G[u]) if(v != pre && v != son[u])  dfs2(v, u, v);
}

int query(int x) {
    pair<int, int> res = {0, 0};
    while(top[x] != 1) {
        res = max(res, sk.query(1, 1, n, dfn[top[x]], dfn[x]));
        if(res.first) return res.second;
        x = fa[top[x]];
    } res = max(res, sk.query(1, 1, n, 1, dfn[x]));
    return res.second;
}

int main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> q;
    for(int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    dfs1(1, 0);
    dfs2(1, 0, 0);
    sk.modify(1, 1, n, 1, 1);
    while(q--) {
        char op; int x; cin >> op >> x;
        if(op == 'Q') cout << query(x) << '\n';
        else sk.modify(1, 1, n, dfn[x], x);
    }
    return 0;
}