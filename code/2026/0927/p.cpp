#include<bits/stdc++.h>
using namespace std;
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
const int N = 1e5 + 10;

int siz[N], son[N], fa[N], dep[N], dfn[N], top[N], w[N], val[N], tim = 0;
int n, q;
vector<int> edge[N];

struct Node { int lcol, rcol, num; };
struct Seg {
    Node s[N << 2];
    int tag[N << 2];
    void pushup(int u) {
        s[u].lcol = s[ls(u)].lcol;
        s[u].rcol = s[rs(u)].rcol;
        s[u].num = s[ls(u)].num + s[rs(u)].num;
        if(s[ls(u)].rcol == s[rs(u)].lcol) s[u].num--;
    }
    void pushdown(int u) {
        if(tag[u] == -1) return;
        s[ls(u)].num = s[rs(u)].num = 1;
        s[ls(u)].lcol = s[ls(u)].rcol = tag[u];
        s[rs(u)].lcol = s[rs(u)].rcol = tag[u];
        tag[ls(u)] = tag[rs(u)] = tag[u];
        tag[u] = -1;
    }
    void build(int u, int l, int r) {
        tag[u] = -1;
        if(l == r) { s[u].lcol = s[u].rcol = w[l]; s[u].num = 1; return; }
        int m = (l + r) >> 1;
        build(ls(u), l, m);
        build(rs(u), m+1, r);
        pushup(u);
    }
    void update(int u, int l, int r, int ql, int qr, int k) {
        if(ql <= l && r <= qr) {
            s[u].lcol = s[u].rcol = k; s[u].num = 1; tag[u] = k; return;
        }
        pushdown(u);
        int m = (l + r) >> 1;
        if(ql <= m) update(ls(u), l, m, ql, qr, k);
        if(m < qr)  update(rs(u), m+1, r, ql, qr, k);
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
} sk;

void dfs1(int u, int pre) {
    siz[u] = 1; fa[u] = pre; dep[u] = dep[pre] + 1; son[u] = 0;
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
    }
    if(dep[x] > dep[y]) swap(x, y);
    sk.update(1, 1, n, dfn[x], dfn[y], k);
}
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
    /* x,y 同链。dfn[x]..dfn[y] 中，dep 小的是浅端。
       lc 贴在 x 这一侧臂的顶端，rc 贴在 y 这一侧。 */
    Node t;
    if(dep[x] <= dep[y]) {
        t = sk.query(1, 1, n, dfn[x], dfn[y]);
        ans += t.num;
        if(t.lcol == lc) ans--;   /* 浅端贴 x 侧臂 */
        if(t.rcol == rc) ans--;   /* 深端贴 y 侧臂 */
    } else {
        t = sk.query(1, 1, n, dfn[y], dfn[x]);
        ans += t.num;
        if(t.lcol == rc) ans--;   /* 浅端贴 y 侧臂 */
        if(t.rcol == lc) ans--;   /* 深端贴 x 侧臂 */
    }
    return ans;
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n >> q;
    for(int i = 1; i <= n; i++) cin >> val[i];
    for(int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        edge[u].push_back(v); edge[v].push_back(u);
    }
    dfs1(1, 0);
    dfs2(1, 1);
    sk.build(1, 1, n);
    while(q--) {
        char op; int a, b, c;
        cin >> op;
        if(op == 'C') { cin >> a >> b >> c; upd_chain(a, b, c); }
        else { cin >> a >> b; cout << qry_chain(a, b) << '\n'; }
    }
    return 0;
}
