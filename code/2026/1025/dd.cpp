#include<bits/stdc++.h>
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
using namespace std;

const int N = 2e5 + 5;
int n, a[N];
struct Line { int l, r, y, w; } line[N * 2];
struct Node { int l, r, w, cover; };
struct Seg_Tree {
    Node node[N << 3];
    void pushup(int u) {
        if(node[u].cover == 0) node[u].w = node[ls(u)].w + node[rs(u)].w;
        else node[u].w = node[u].r - node[u].l + 1;
    }
    void build(int u, int l, int r) {
        node[u].l = l;
        node[u].r = r;
        node[u].w = 0;
        node[u].cover = 0;
        if(l == r) return;
        build(ls(u), l, mid);
        build(rs(u), mid + 1, r);
    }
    void modify(int u, int l, int r, int k) {
        if(node[u].l > r || node[u].r < l) return;
        if(node[u].l >= l && node[u].r <= r) {
            node[u].cover += k;
            pushup(u); return;
        }
        modify(ls(u), l, r, k);
        modify(rs(u), l, r, k);
        pushup(u);
    }
    int query(int u, int l, int r) {
        if(node[u].l > r || node[u].r < l) return 0;
        if(node[u].l >= l && node[u].r <= r) return node[u].w;
        if(node[u].cover) return min(r, node[u].r) - max(l, node[u].l) + 1;
        return query(ls(u), l, r) + query(rs(u), l, r);
    }
}sk;

void solve() {
    cin >> n;
    int cnt = 0;
    for(int i = 1; i <= n; i++) cin >> a[i];
    map<int, vector<int>> v;
    for(int i = 1; i <= n; i++) v[a[i]].push_back(i);
    for(auto it = v.begin(); it != v.end(); ++it) {
        vector<int> t = it->second;
        t.push_back(n + 1);
        int lst = 0;
        for(int i = 0; i < t.size() - 1; i++) {
            int now = t[i], nxt = t[i + 1];
            line[++cnt] = {now, nxt - 1, lst + 1, +1};
            line[++cnt] = {now, nxt - 1, now + 1, -1};
            lst = now;
        }
    }
    sort(line + 1, line + cnt + 1, [](Line  &x, Line &y) { return x.y < y.y; });
    sk.build(1, 1, n);
    int pos = 0;
    for(int i = 1; i <= n; i++) {
        while(pos + 1 <= cnt && line[pos + 1].y <= i) pos++,
            sk.modify(1, line[pos].l, line[pos].r, line[pos].w);
        if(sk.query(1, i, n) != n - i + 1) { cout << "boring\n"; return; }
    }
    cout << "non-boring\n";
}

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) solve();

    return 0;
}