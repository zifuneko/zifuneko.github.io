#include<bits/stdc++.h>
#define int long long
#define mid ((l + r) >> 1)
using namespace std;

const int N = 1e6 + 5;
struct Qry {
    int a, b, c, w;
    bool operator!=(const Qry& x) const {
        return a != x.a || b != x.b || c != x.c;
    }
} q[N];

int n, m, cnt, c[2 * N], ans[N];
struct Node { int w, l, r; };
struct Segment_tree {
    Node s[N * 60];
    int seg = 0;
    void pushup(int u) { s[u].w = s[s[u].l].w + s[s[u].r].w; }
    void modify(int &u, int l, int r, int pos, int k) {
        if(u == 0) u = ++seg;
        if(l == r) return s[u].w += k, void();
        if(pos <= mid) modify(s[u].l, l, mid, pos, k);
        else modify(s[u].r, mid + 1, r, pos, k);
        pushup(u); 
    }
    int query(int u, int l, int r, int ql, int qr) {
        if(u == 0) return 0;
        if(ql <= l && r <= qr) return s[u].w;
        int res = 0;
        if(ql <= mid) res += query(s[u].l, l, mid, ql, qr);
        if(qr > mid) res += query(s[u].r, mid + 1, r, ql, qr);
        return res;
    }
} sk;

void add(int x, int y, int k) { for(; x <= m; x += x&-x) sk.modify(c[x], 1, m, y, k); }
int query(int x, int y) { int res = 0; while(x) res += sk.query(c[x], 1, m, 1, y), x -= x&-x; return res; }

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        cin >> q[i].a >> q[i].b >> q[i].c;
    sort(q + 1, q + n + 1, [](auto x, auto y) { 
        if(x.a != y.a) return x.a < y.a;
        if(x.b != y.b) return x.b < y.b;
        return x.c < y.c; 
    });
    int now = 0;
    for(int i = 1; i <= n; i++) {
        ++now;
        if(i == n || q[i] != q[i + 1]) {
            q[++cnt] = q[i];
            q[cnt].w = now, now = 0;
        }
    }
    for(int i = 1; i <= cnt; i++) {
        ans[query(q[i].b, q[i].c) + q[i].w - 1] += q[i].w;
        add(q[i].b, q[i].c, q[i].w);
    }
    for(int i = 0; i < n; i++) cout << ans[i] << endl;
    return 0;
}