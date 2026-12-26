#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)

const int N = 2e5 + 5;
int n, val[N]; // 是离散化之后的真实 y 坐标数组
struct Line { int x, d, u, w; } line[N]; // x 坐标、上界、下界、增加/减少
struct Node { int l, r, cover, len; };
struct Seg_tree {
    Node node[N << 3];
    void pushup(int u) {
        if(node[u].cover) node[u].len = node[u].r - node[u].l; // 整个区间被覆盖
        else node[u].len = node[ls(u)].len + node[rs(u)].len; // 区间没有被整体覆盖，有效长度是左右两个子节点的有效长度的和。
    }
    void build(int u, int l, int r) {
        node[u].l = val[l];
        node[u].r = val[r];
        if(r - l <= 1) return;
        build(ls(u), l, mid); // 左闭右开区间建树，区间长度即 r - l
        build(rs(u), mid, r); // [l, r)，叶子是相邻的两个数
    }
    void modify(int u, int ql, int qr, int val) { // [ql, qr)
        if(ql <= node[u].l && node[u].r <= qr) {
            // 只要父节点有 cover，就永远不会读取子节点的值，直接返回
            node[u].cover += val;
            pushup(u);
            return;
        }
        if(ql < node[ls(u)].r) modify(ls(u), ql, qr, val); // 左区间有交集
        if(node[rs(u)].l < qr) modify(rs(u), ql, qr, val); // 右区间有交集
        pushup(u);
    }
} sk;

int work() {
    sort(val + 1, val + 2 * n + 1);
    sort(line + 1, line + 2 * n + 1, [](Line a, Line b) { 
        return a.x < b.x; 
    });
    int len = unique(val + 1, val + 2 * n + 1) - (val + 1);
    sk.build(1, 1, len);

    int ans = 0;
    for(int i = 1; i <= 2 * n; i++) {
        // 根节点保存着当前 y 轴上被矩形覆盖的总长度，乘以两条相邻竖扫描线之间的水平宽度即是面积
        ans += sk.node[1].len * (line[i].x - line[i - 1].x);
        // 更新线段树
        sk.modify(1, line[i].d, line[i].u, line[i].w);
    }
    return ans;
}

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);

    cin >> n;
    for (int i = 1; i <= n; ++i) {
        int d, l, u, r;
        cin >> d >> l >> u >> r;
        val[i] = d; val[n + i] = u;
        line[i] = {l, d, u, 1}; line[n + i] = {r, d, u, -1};
    }
    cout << work() << endl;

    return 0;
}
