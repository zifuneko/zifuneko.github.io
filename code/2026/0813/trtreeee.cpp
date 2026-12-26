#include<bits/stdc++.h>
#define mid ((l + r) >> 1)
#define int long long
using namespace std;

const int N = 1e6 + 5;
constexpr int ext = 2, lim = 1e8 + ext;
struct Node { int w, l, r; };
int n, m, a[N], c[N];
struct Segment {
    Node s[N * 30];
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
    // ro 存储当前区间对应所有线段树的节点，共 cnt 个
    int roAdd[35], roDel[35], cntAdd = 0, cntDel; 
    int find_rank(int l, int r, int k) {
        if(l == r) return l;
        int res = 0;
        for(int i = 1; i <= cntAdd; i++) res += s[s[roAdd[i]].l].w;
        for(int i = 1; i <= cntDel; i++) res -= s[s[roDel[i]].l].w;
        if(k <= res) {
            for(int i = 1; i <= cntAdd; i++) roAdd[i] = s[roAdd[i]].l;
            for(int i = 1; i <= cntDel; i++) roDel[i] = s[roDel[i]].l;
            return find_rank(l, mid, k);
        } else {
            for(int i = 1; i <= cntAdd; i++) roAdd[i] = s[roAdd[i]].r;
            for(int i = 1; i <= cntDel; i++) roDel[i] = s[roDel[i]].r;
            return find_rank(mid + 1, r, k - res);
        }
    }
} sk;
int find_rank(int l, int r, int k) {
    sk.cntAdd = 0; sk.cntDel = 0;
    for(int i = r; i; i -= i&-i) sk.roAdd[++sk.cntAdd] = c[i];
    for(int i = l - 1; i; i -= i&-i) sk.roDel[++sk.cntDel] = c[i];
    return sk.find_rank(1, lim, k);
}
// 对 (x, y) 加 k
void modify(int x, int y, int k) { while(x <= n) sk.modify(c[x], 1, lim, y, k), x += x&-x; }
int query(int l, int r, int ql, int qr) {
    int res = 0;
    for(int i = l - 1; i; i -= i&-i) res -= sk.query(c[i], 1, lim, ql, qr);
    for(int i = r; i; i -= i&-i) res += sk.query(c[i], 1, lim, ql, qr);
    return res;
}

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= n; i++) a[i] += ext;
    for(int i = 1; i <= n; i++) modify(i, a[i], 1);
    for(int i = 1; i <= m; i++) {
        int l, r, k, pos, opt;
        cin >> opt;
        if(opt == 1) {
            cin >> l >> r >> k; k += ext;
            cout << query(l, r, 1, k - 1) + 1 << "\n";
        } else if(opt == 2) {
            cin >> l >> r >> k;
            cout << find_rank(l, r, k) - ext << "\n";
        } else if(opt == 3) {
            cin >> pos >> k; k += ext;
            modify(pos, a[pos], -1);
            a[pos] = k;
            modify(pos, a[pos], +1);
        } else if(opt == 4) {
            cin >> l >> r >> k; k += ext;
            int x = query(l, r, 1, k - 1); 
            if(x == 0) cout << "-2147483647" << '\n';
            else cout << find_rank(l, r, x) - ext << '\n';
        } else {
            cin >> l >> r >> k; k += ext;
            int x = query(l, r, 1, k) + 1;
            if(x > r - l + 1) cout << "2147483647" << '\n';
            else cout << find_rank(l, r, x) - ext << '\n';
        }
    }
    return 0;
}