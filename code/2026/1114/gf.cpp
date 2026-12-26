
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e6 + 5;
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)

struct Node { int mx, mn; };
const int INF = 1e18;
int n, q, val[N];
struct Seg_tree {
    Node s[N << 2];
    void pushup(int u) { 
        s[u].mx = max(s[ls(u)].mx, s[rs(u)].mx); 
        s[u].mn = min(s[ls(u)].mn, s[rs(u)].mn);
    }
    void build(int u, int l, int r) {
        if (l == r) { 
            if(val[l] == -1) s[u].mn = INF, s[u].mx = -INF;
            else s[u].mn = s[u].mx = val[l]; 
            return;
        }
        build(ls(u), l, mid);
        build(rs(u), mid + 1, r);
        pushup(u);
    }
    void modify(int u, int l, int r, int x, int k) {
        if(l == r) { 
            if(k == -1) s[u].mn = INF, s[u].mx = -INF;
            else s[u].mn = s[u].mx = k; return; }
        if(x <= mid) modify(ls(u), l, mid, x, k);
        if(x > mid) modify(rs(u), mid + 1, r, x, k);
        pushup(u);
    }
    Node query(int u, int l, int r, int ql, int qr) {
        if(ql <= l && r <= qr) return s[u];
        Node res = {-INF, INF};
        if(ql <= mid) {
            Node rg = query(ls(u), l, mid, ql, qr);
            res.mx = max(res.mx, rg.mx);
            res.mn = min(res.mn, rg.mn);
        } if(mid < qr) {
            Node rg = query(rs(u), mid + 1, r, ql, qr);
            res.mx = max(res.mx, rg.mx);
            res.mn = min(res.mn, rg.mn);
        } return res;
    }
} sk;

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> q;
    for (int i = 1; i <= n; ++i) cin >> val[i];
    sk.build(1, 1, n);
    while(q--) {
        int op, l, r; cin >> op >> l >> r;
        if(op == 1) {
            sk.modify(1, 1, n, l, r);
        } else {
            Node res = sk.query(1, 1, n, l, r);
            if(res.mn == INF || (res.mn == res.mx && res.mn > 0)) cout << "Yes" << '\n';
            else cout << "No" << '\n';
        }
    }
    return 0;
}
