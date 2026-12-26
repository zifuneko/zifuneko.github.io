
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mid ((l + r) >> 1)

const int M = 1e6 + 5;
int n, root[M], val[M], num[M], ver;
struct Node { int l, r; char w; };
struct Persistent_Seg_tree {
    int cnt = 0;
    Node node[M << 5];
    int build(int l, int r) {
        int now = ++cnt;
        if(l == r) node[now] = {0, 0, 0};
        else node[now] = {build(l, mid), build(mid + 1, r), 0};
        return now;
    }
    char query(int now, int l, int r, int pos) {
        if(l == r) return node[now].w;
        else if(pos <= mid) return query(node[now].l, l, mid, pos);
        else return query(node[now].r, mid + 1, r, pos);
    }
    int modify(int now, int l, int r, int pos, char val) {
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
    cin >> n;
    root[0] = sk.build(1, n);
    for(int i = 1; i <= n; i++) {
        char op; cin >> op;
        if(op == 'T') {
            char c; cin >> c;
            num[ver + 1] = num[ver] + 1;
            root[ver + 1] = sk.modify(root[ver], 1, n, num[ver + 1], c);
            ver++;
        } else if(op == 'U') {
            int x; cin >> x;
            num[ver + 1] = num[ver - x];
            root[ver + 1] = root[ver - x];
            ver++;
        } else {
            int x; cin >> x;
            cout << sk.query(root[ver], 1, n, x) << endl;
        }
    }
    return 0;
}