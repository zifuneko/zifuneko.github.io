#include<bits/stdc++.h>
#define int long long
#define mid ((l + r) >> 1)
using namespace std;

const int N = 1e5 + 5;
struct qwq {
    int a, b, c, w;
    bool operator!=(const qwq & x) const { return a != x.a || b != x.b || c != x.c; }
} v[N];
int n, m, cnt, c[2 * N], ans[N];
struct Node {int w, l, r;};
struct Segment {
    Node s[N * 60];
    int seg = 0;
    void modify(int &u, int l, int r, int p, int k) { // 单点 p 加 k
        if(u == 0) u = ++seg;
        if(l == r) return s[u].w += k, void();
        if(p <= mid) modify(s[u].l, l, mid, p, k);
        else modify(s[u].r, mid + 1, r, p, k);
        s[u].w = s[s[u].l].w + s[s[u].r].w;
    }
    int query(int u, int l, int r, int ql, int qr) { // 求 [ql, qr] 区间和
        if(u == 0) return 0;
        if(ql <= l && r <= qr) return s[u].w;
        int res = 0;
        if(ql <= mid) res += query(s[u].l, l, mid, ql, qr);
        if(qr > mid) res += query(s[u].r, mid + 1, r, ql, qr);
        return res;
    }
} sk;
// 位置 (x, y) 单点加
void tree_add(int x, int y, int k) { while(x <= m) sk.modify(c[x], 1, m, y, k), x += x&-x; }
// 求以 (1, 1) 为左下角 (x, y) 为右上角的矩形区域和
int tree_query(int x, int y) { int res = 0; while(x) res += sk.query(c[x], 1, m, 1, y), x -= x&-x; return res; }
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        cin >> v[i].a >> v[i].b >> v[i].c;
    sort(v + 1, v + n + 1, [](auto x, auto y) { 
        if(x.a != y.a) return x.a < y.a;
        if(x.b != y.b) return x.b < y.b;
        return x.c < y.c; 
    });
    int now = 0;
    for(int i = 1; i <= n; i++) {
        ++now;
        if(i == n || v[i] != v[i + 1]) 
            v[++cnt] = v[i],
            v[cnt].w = now, now = 0;
    }
    for(int i = 1; i <= cnt; i++) {
        ans[tree_query(v[i].b, v[i].c) + v[i].w - 1] += v[i].w; 
        tree_add(v[i].b, v[i].c, v[i].w);
    } for(int i = 0; i < n; i++) cout << ans[i] << endl;
    
    return 0;
}