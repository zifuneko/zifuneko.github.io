
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mid ((l + r) >> 1)

const int M = 1e6 + 5;
int n, q, root[M], val[M], pos[M], tmp[M];
struct Node { int l, r, num; };
struct Persistent_Seg_tree {
    int cnt = 0;
    Node node[M << 5];
    int build(int l, int r) {
        int u = ++cnt;
        if(l == r) node[u] = {0, 0, 0};
        else node[u] = {build(l, mid), build(mid + 1, r), 0};
        return u;
    }
    int query(int u, int v, int l, int r, int rank) {
        int num = node[node[v].l].num - node[node[u].l].num;
        if(l == r) return l;
        else if(rank <= num) return query(node[u].l, node[v].l, l, mid, rank);
        else return query(node[u].r, node[v].r, mid + 1, r, rank - num);
    }
    int modify(int u, int l, int r, int pos, int val) {
        node[++cnt] = { node[u].l, node[u].r, node[u].num + val};
        u = cnt;
        if(l == r) return u;
        else if(pos <= mid) node[u].l = modify(node[u].l, l, mid, pos, val);
        else node[u].r = modify(node[u].r, mid + 1, r, pos, val);
        return u;
    }
} sk;

int Discretize(int n) {
    memcpy(tmp, val, sizeof(val));
    sort(tmp + 1, tmp + n + 1);
    int len = unique(tmp + 1, tmp + n + 1) - (tmp + 1);
    for(int i = 1; i <= n; i++) 
        pos[i] = lower_bound(tmp + 1, tmp + len + 1, val[i]) - tmp;
    return len;
}

signed main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> n >> q;
    for(int i = 1; i <= n; i++) cin >> val[i];
    int len = Discretize(n);
    root[0] = sk.build(1, len);
    for(int i = 1; i <= n; i++) 
        root[i] = sk.modify(root[i - 1], 1, n, pos[i], 1);
    for(int i = 1; i <= q; i++) {
        int l, r, k;
        cin >> l >> r >> k;
        cout << tmp[sk.query(root[l - 1], root[r], 1, n, k)] << "\n";
    }
    return 0;
}