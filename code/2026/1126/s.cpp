#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mid ((l + r) >> 1)
#define ls(u) (u << 1)
#define rs(u) (u << 1 | 1)

const int N = 2e5 + 5;
struct Line { int x, l, r, w; } l[N];
int x[N], cnt, y[N];

struct Segment_Tree {
    int tag[N << 2];
    void modify(int u, int l, int r, int ql, int qr, int w) {
        if(ql <= l && r <= qr) { tag[u] += w; return; }
        if(ql <= mid) modify(ls(u), l, mid, ql, qr, w);
        if(mid < qr) modify(rs(u), mid + 1, r, ql, qr, w);
    }
    int query(int u, int l, int r, int ql, int qr) {
        if(tag[u]) { return y[min(qr, r) + 1] - y[max(ql, l)]; }
        if(l == r) return 0;
        int res = 0;
        if(ql <= mid) res += query(ls(u), l, mid, ql, qr);
        if(mid < qr) res += query(rs(u), mid + 1, r, ql, qr);
        return res;
    }
} sk;

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int n; cin >> n;
    for(int i = 1; i <= n; i++) {
        int a, b, c, d; cin >> a >> b >> c >> d;
        l[++cnt] = {a, b, d, 1}, y[cnt] = b; 
        l[++cnt] = {c, b, d, -1}, y[cnt] = d;
    }
    sort(y + 1, y + cnt + 1);
    sort(l + 1, l + cnt + 1, [](Line a, Line b) { return a.x < b.x; });
    int num = unique(y + 1, y + cnt + 1) - (y + 1);

    int last = l[1].x, ans = 0;
    int L = lower_bound(y + 1, y + num + 1, l[1].l) - y;
    int R = lower_bound(y + 1, y + num + 1, l[1].r) - y - 1;
    sk.modify(1, 1, num, L, R, l[1].w);

    for(int i = 2; i <= cnt; i++) {
        int L = lower_bound(y + 1, y + num + 1, l[i].l) - y;
        int R = lower_bound(y + 1, y + num + 1, l[i].r) - y - 1;
        ans += sk.query(1, 1, num, 1, num) * (l[i].x - last);
        sk.modify(1, 1, num, L, R, l[i].w);
        last = l[i].x;
    }
    cout << ans;
    return 0;
}