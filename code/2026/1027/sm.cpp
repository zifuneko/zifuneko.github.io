#include<bits/stdc++.h>
using namespace std;
#define int long long
#define ls(u) (u << 1)
#define rs(u) (u << 1 | 1)
#define mid ((l + r) >> 1)
const int N = 2e5 + 5;
struct Line { int x, l, r, w; };
vector<Line> line;
int v[N];
struct Segment {
    int cov[N << 3], w[N << 3];
    void pushup(int u, int l, int r) {
        if(cov[u]) w[u] = v[r + 1] - v[l];
        else w[u] = w[ls(u)] + w[rs(u)];
    }
    void modify(int u, int l, int r, int ql, int qr, int k) {
        if(ql <= l && r <= qr) { cov[u] += k; pushup(u, l, r); return; }
        if(ql <= mid) modify(ls(u), l, mid, ql, qr, k);
        if(mid < qr) modify(rs(u), mid + 1, r, ql, qr, k);
        pushup(u, l, r);
    }
} sk;

signed main() {
    ios::sync_with_stdio(false);
    int n; cin >> n;
    for(int i = 1; i <= n; i++) {
        int xu, yu, xd, yd;
        cin >> xu >> yu >> xd >> yd;
        v[i] = yu; v[i + n] = yd;
        line.push_back({xu, yu, yd, 1});
        line.push_back({xd, yu, yd, -1});
    }
    sort(v + 1, v + 2 * n + 1);
    sort(line.begin(), line.end(), [](Line a, Line b) { return a.x < b.x; });
    int len = unique(v + 1, v + 2 * n + 1) - (v + 1);
    int ans = 0, lastx = line[0].x;
    for(auto [x, l, r, w] : line) {
        ans += sk.w[1] * (x - lastx);
        int L = lower_bound(v + 1, v + len + 1, l) - v;
        int R = lower_bound(v + 1, v + len + 1, r) - v;
        sk.modify(1, 1, len - 1, L, R - 1, w);
        lastx = x;
    }
    cout << ans;
    return 0;
}