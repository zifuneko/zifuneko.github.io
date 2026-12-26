#include<bits/stdc++.h>
using namespace std;
#define int long long
#define ls(u) (u << 1)
#define rs(u) (u << 1 | 1)
#define mid ((l + r) >> 1)

const int N = 2e5 + 5;
int n, v[N];
struct Line { int x, l, r, w; } l[N];
struct Segment {
    int cover[N << 3], len[N << 3];
    void pushup(int u, int l, int r) {
        if(cover[u]) len[u] = v[r + 1] - v[l];
        else len[u] = len[ls(u)] + len[rs(u)];
    }
    void modify(int u, int l, int r, int ql, int qr, int val) {
        if(l > qr || r < ql) return;
        if(ql <= l && r <= qr) { cover[u] += val; pushup(u, l, r); return; }
        modify(ls(u), l, mid, ql, qr, val);
        modify(rs(u), mid + 1, r, ql, qr, val);
        pushup(u, l, r);
    }
}sk;

int work() {
    sort(v + 1, v + 2 * n + 1);
    sort(l + 1, l + 2 * n + 1, [](Line a, Line b) { return a.x < b.x; });
    int len = unique(v + 1, v + 2 * n + 1) - (v + 1);
    int ans = 0;
    for(int i = 1; i <= 2 * n; i++) {
        ans += sk.len[1] * (l[i].x - l[i - 1].x);
        int L = lower_bound(v + 1, v + len + 1, l[i].l) - v;
        int R = lower_bound(v + 1, v + len + 1, l[i].r) - v;
        sk.modify(1, 1, len, L, R - 1, l[i].w);
    } return ans;
}

signed main() {
    cin >> n;
    for(int i = 1; i <= n; i++) {
        int a1, b1, a2, b2;
        cin >> a1 >> b1 >> a2 >> b2;
        v[i] = b1; v[i + n] = b2;
        l[i] = {a1, b1, b2, 1};
        l[i + n] = {a2, b1, b2, -1};
    } cout << work() << endl;
    return 0;
}