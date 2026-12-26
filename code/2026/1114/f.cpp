#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mid ((l + r) >> 1)
const int N = 1e6 + 5;
int n, m, cnt, c[2 * N], ans[N];
struct basic { int v, p; } val[N];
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

void add(int x, int y, int k) { for(; x <= n; x += x&-x) sk.modify(c[x], 1, n, y, k); }
int query(int x, int y) { int res = 0; while(x) res += sk.query(c[x], 1, n, 1, y), x -= x&-x; return res; }

struct No { int v, t; };
vector<No> x;
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> val[i].v, val[i].p = i;
    sort(val + 1, val + n + 1, [](basic a, basic b) { return a.v < b.v; });
    for(int i = 1; i <= m; i++) {
        int inp; cin >> inp;
        x.push_back({inp, i});
    } sort(x.begin(), x.end(), [](No a, No b) { return a.v < b.v; });
    int l = 0;
    for(int i = 1; i <= n; i++) {
        if(l < m && i == x[l].v) {l++; continue;}
        int p = val[i].p;
        ans[m + 1] += (p - 1ll) - query(p - 1, i);
        ans[m + 1] += query(n, n) - query(n, i - 1) - query(p - 1, n) + query(p - 1, i - 1);
        add(val[i].p, i, 1);
    } sort(x.begin(), x.end(), [](No a, No b) { return a.t > b.t; });

    for(auto [v, t] : x) {
        int p = val[v].p;
        ans[t] += (p - 1ll) - query(p - 1, v);
        ans[t] += query(n, n) - query(n, v - 1) - query(p - 1, n) + query(p - 1, v - 1);
        ans[t] += ans[t + 1];
        add(p, v, 1);
    }
    for(int i = 1; i <= m; i++) cout << ans[i] << '\n';
    return 0;
}