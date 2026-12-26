
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mid ((l + r) >> 1)

const int M = 1e6 + 5;
int n, q, root[M], val[M];
struct Node { int l, r, w; };
struct Persistent_Seg_tree {
    int cnt = 0;
    Node node[M << 5];
    int build(int l, int r) {
        int now = ++cnt;
        if(l == r) node[now] = {0, 0, val[l]};
        else node[now] = {build(l, mid), build(mid + 1, r), 0};
        return now;
    }
    int query(int now, int l, int r, int pos) {
        if(l == r) return node[now].w;
        else if(pos <= mid) return query(node[now].l, l, mid, pos);
        else return query(node[now].r, mid + 1, r, pos);
    }
    int modify(int now, int l, int r, int pos, int val) {
        node[++cnt] = node[now];
        now = cnt;
        if(l == r) node[now].w = val;
        else if(pos <= mid) node[now].l = modify(node[now].l, l, mid, pos, val);
        else node[now].r = modify(node[now].r, mid + 1, r, pos, val);
        return now;
    }
} sk;

signed main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> n >> q;
    for(int i = 1; i <= n; i++) cin >> val[i];
    root[0] = sk.build(1, n);
    for(int i = 1; i <= q; i++) {
        int ver, op, pos;
        cin >> ver >> op >> pos;
        if(op == 1) {
            int w; cin >> w;
            root[i] = sk.modify(root[ver], 1, n, pos, w);
        } else {
            root[i] = root[ver];
            cout << sk.query(root[i], 1, n, pos) << "\n";
        }
    }
    return 0;
}