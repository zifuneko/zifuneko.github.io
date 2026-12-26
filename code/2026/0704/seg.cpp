
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5e5 + 5;

#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int n, m, val[N];
struct Node { int sum, lmax, rmax, ans; };
struct Seg_tree {
    Node node[N << 2];
    void pushup(Node &u, Node l, Node r) { // 更新
        u.sum = l.sum + r.sum;
        u.ans = max({l.ans, r.ans, l.rmax + r.lmax});
        u.lmax = max(l.lmax, l.sum + r.lmax); 
        u.rmax = max(r.rmax, r.sum + l.rmax); 
    }
    void build(int u, int l, int r) {
        if (l == r) { node[u].sum = node[u].lmax = node[u].rmax = node[u].ans = val[l]; return; }
        build(ls(u), l, mid);
        build(rs(u), mid + 1, r);
        pushup(node[u], node[ls(u)], node[rs(u)]);
    }
    Node query(int u, int l, int r, int ql, int qr) {
        if (l >= ql && r <= qr) return node[u]; // 完全包含
        if (qr <= mid) return query(ls(u), l, mid, ql, qr); // 在左子树上
        if (ql > mid) return query(rs(u), mid + 1, r, ql, qr); // 在右子树上
        Node res; pushup(res, query(ls(u), l, mid, ql, qr), query(rs(u), mid + 1, r, ql, qr)); // 横跨左右子树
        return res;
        // 不会出现 query 到没有交集的情况，因为每次只有有交集的时候才会往下递归，自动的就把没有交集的地方删除了。
    }
    void modify(int u, int l, int r, int pos, int x) {
        if (l == r) { node[u].sum = node[u].lmax = node[u].rmax = node[u].ans = val[l] = x; return; }
        if (pos <= mid) modify(ls(u), l, mid, pos, x);
        if (mid < pos) modify(rs(u), mid + 1, r, pos, x);
        pushup(node[u], node[ls(u)], node[rs(u)]);
    }
} sk;

signed main()
{
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> val[i];
    sk.build(1, 1, n);

    for (int i = 1; i <= m; i++) {
        int opt, a, b, p, s;
        cin >> opt;
        if (opt == 1) {
            cin >> a >> b; if(a > b) swap(a, b);
            cout << sk.query(1, 1, n, a, b).ans << endl;
        } else {cin >> p >> s; sk.modify(1, 1, n, p, s);}
    }

    return 0;
}
