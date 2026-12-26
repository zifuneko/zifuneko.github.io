#include<bits/stdc++.h>
using namespace std;

const int N = 1e6 + 5;
int cnt = 0, in[N], out[N], dfn[N];
vector<int> G[N];

#define int long long
void dfs(int u, int pre) {
    in[u] = ++cnt; dfn[cnt] = u;
    for(int v : G[u])
        if(v != pre)
            dfs(v, u);
    out[u] = cnt;
}

#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int n, m, r, a, op, x, val[N];
struct Seg_tree {
    int node[N << 2], tag[N << 2];
    void pushup(int u) { node[u] = node[ls(u)] + node[rs(u)]; }
    void maketag(int u, int l, int r, int x) {
        tag[u] += x;
        node[u] += (r - l + 1) * x;
    }
    void build(int u, int l, int r) {
        if (l == r) { node[u] = val[dfn[l]]; return; }
        build(ls(u), l, mid);
        build(rs(u), mid + 1, r);
        pushup(u);
    }
    void pushdown(int u, int l, int r) {
        if(tag[u] == 0) return;
        maketag(ls(u), l, mid, tag[u]);
        maketag(rs(u), mid + 1, r, tag[u]);
        tag[u] = 0;
    }
    int query(int u, int l, int r, int ql, int qr) {
        if (l >= ql && r <= qr) return node[u];
        pushdown(u, l, r);
        int res = 0;
        if (ql <= mid) res += query(ls(u), l, mid, ql, qr);
        if (qr > mid) res += query(rs(u), mid + 1, r, ql, qr);
        return res;
    }
    void modify(int u, int l, int r, int ql, int qr, int val) {
        if (l >= ql && r <= qr) return maketag(u, l, r, val);
        pushdown(u, l, r);
        if (ql <= mid) modify(ls(u), l, mid, ql, qr, val);
        if (mid < qr) modify(rs(u), mid + 1, r, ql, qr, val);
        pushup(u);
    }
} sk;

signed main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> n >> m >> r;
    for(int i = 1; i <= n; i++) cin >> val[i];
    for(int i = 1; i < n; i++) {
        int x, y; cin >> x >> y;
        G[x].push_back(y);
        G[y].push_back(x);
    }
    dfs(r, 0);
    sk.build(1, 1, n);
    for(int i = 1; i <= m; i++) {
        cin >> op;
        if(op == 1) {
            cin >> a >> x;
            sk.modify(1, 1, n, in[a], out[a], x);
        } else if(op == 2) {
            cin >> a;
            cout << sk.query(1, 1, n, in[a], out[a]) << endl;
        }
    }
    return 0;
}