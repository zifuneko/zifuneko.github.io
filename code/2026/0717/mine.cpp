#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 4e5 + 5;
#define lim 1e7
#define mid ((l + r) >> 1)
struct Segment_tree {
    int num[N], lson[N], rson[N], cnt = 1;
    inline int ls(int u) { return (lson[u] ? lson[u] : lson[u] = ++cnt); }
    inline int rs(int u) { return (rson[u] ? rson[u] : rson[u] = ++cnt); }
    void pushup(int u) { num[u] = num[ls(u)] + num[rs(u)]; }
    int query_num(int u, int l, int r, int val) {
        if(l == r) return num[u];
        if(val <= mid) return query_num(ls(u), l, mid, val);
        if(val > mid) return query_num(rs(u), mid + 1, r, val);
    } // 查询 val 的个数
    int query_rank(int u, int l, int r, int val) {
        if(l == r) return 1;
        if(val <= mid) return query_rank(ls(u), l, mid, val);
        if(val > mid) return num[ls(u)] + query_rank(rs(u), mid + 1, r, val);
    } // 查询 val 是第几小（左偏）
    int query_val(int u, int l, int r, int rank) {
        if(l == r) return l;
        if(rank <= num[ls(u)]) return query_val(ls(u), l, mid, rank);
        return query_val(rs(u), mid + 1, r, rank - num[ls(u)]);
    } // 找第 rank 小的数
    void modify(int u, int l, int r, int pos, int val) {
        if(l == r) { num[u] += val; return; }
        if(pos <= mid) modify(ls(u), l, mid, pos, val);
        if(pos > mid) modify(rs(u), mid + 1, r, pos, val);
        pushup(u);
    } // 修改 pos 的个数
    int query_pre(int val) {
        int rank = query_rank(1, -lim, lim, val);
        return query_val(1, -lim, lim, rank - 1);
    } // 找 val 的前驱
    int query_nxt(int val) {
        int rank = query_rank(1, -lim, lim, val);
        return query_val(1, -lim, lim, rank + query_num(1, -lim, lim, val));
    } // 找 val 的后继
} sk;

signed main() {
    ios::sync_with_stdio(false);

    int q; cin >> q;
    while (q--) {
        int op, x; cin >> op >> x;
        if (op == 1) sk.modify(1, -lim, lim, x, 1);
        else if (op == 2) sk.modify(1, -lim, lim, x, -1);
        else if (op == 3) {
            sk.modify(1, -lim, lim, x, 1);
            cout << sk.query_rank(1, -lim, lim, x) << endl;
            sk.modify(1, -lim, lim, x, -1);
        } else if (op == 4) { cout << sk.query_val(1, -lim, lim, x) << endl;
        } else if (op == 5) {
            sk.modify(1, -lim, lim, x, 1);
            cout << sk.query_pre(x) << endl;
            sk.modify(1, -lim, lim, x, -1);
        } else {
            sk.modify(1, -lim, lim, x, 1);
            cout << sk.query_nxt(x) << endl;
            sk.modify(1, -lim, lim, x, -1);
        }
    }
    return 0;
}
