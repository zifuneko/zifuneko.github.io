
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mid ((l + r) >> 1)

const int N = 1e6 + 5;
int n, q, root[N], val[N];
struct Node { int l, r, w; }; // 左儿子编号 l，右儿子编号 r，存储的是下标，点权值 w
struct President_Seg {
    int cnt = 0; // 节点编号
    Node node[N << 5];
    int build(int l, int r) {
        int u = ++cnt; // 建新点
        if(l == r) node[u] = {0, 0, val[l]}; // 叶子节点无儿子编号
        else node[u] = {build(l, mid), build(mid + 1, r), 0};
        return u; // 返回当前节点的编号
    }
    int modify(int u, int l, int r, int pos, int val) { // 函数变量中 u 指当前节点编号，是下标、l, r 是值域范围，指当前节点 u 所覆盖的区间 [l, r]，区分于结构体 l, r 所代表的意义
        node[++cnt] = node[u]; // 复制节点
        u = cnt; // 记录复制后节点编号
        if(l == r) node[u].w = val; // 叶子修改
        else if(pos <= mid) node[u].l = modify(node[u].l, l, mid, pos, val); // 修改左边直接覆盖左儿子
        else node[u].r = modify(node[u].r, mid + 1, r, pos, val); // 修改右边直接修改右儿子
        // 由于节点的信息是复制的，因此只需要修改（覆盖）扩展后的父子关系
        return u; // 返回当前节点的编号
    }
    int query(int u, int l, int r, int pos) {
        if(l == r) return node[u].w; // 返回叶子节点的值
        if(pos <= mid) return query(node[u].l, l, mid, pos); // 在左儿子的区间上
        else return query(node[u].r, mid + 1, r, pos); // 在右儿子的区间上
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