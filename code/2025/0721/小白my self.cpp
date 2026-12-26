
#include<bits/stdc++.h>
using namespace std;

const int MAX = 5e5+5;
#define lson(x) (x << 1)
#define rson(x) (x << 1 | 1)
#define mid ((l + r) >> 1)

int n, m, a[MAX];
struct Node{int l, r; long long max, lmax, rmax, sum;}
tree[MAX << 2];

bool out(int u, int l, int r) {if(tree[u].l > r || tree[u].r < l) return 1; return 0;} // 判断节点u是否完全在查询区间[l,r]之外
bool in(int u, int l, int r) {if(tree[u].l >= l && tree[u].r <= r) return 1; return 0;} // 判断节点u是否完全包含在查询区间[l,r]内

/*
max 最大连续字段和
lmax 从区间左端点开始的连续子序列的最大和
ramx 从区间右端点开始的连续子序列的最大和
sum [l, r]中所有节点和

区间最大子段和可能是：左子区间的最大子段和；右子区间的最大子段和；左子区间的右最大+右子区间的左最大
tree[u].max = max({tree[lson].max, tree[rson].max, tree[lson].rmax + tree[rson].lmax});
从左开始的最大子段和可能是：左子区间的从左最大；左子区间的总和+右子区间的从左最大
tree[u].lmax = max(tree[lson].lmax, tree[lson].sum + tree[rson].lmax);
从右开始的最大子段和可能是：右子区间的从右最大；右子区间的总和+左子区间的从右最大
tree[x].rmax = max(tree[rson].rmax, tree[rson].sum + tree[lson].rmax);
*/
void pushup(Node& root, Node l, Node r)
{
    root.sum = l.sum + r.sum;
    root.max = max({l.max, r.max, l.rmax + r.lmax});
    root.lmax = max(l.lmax, l.sum + r.lmax);
    root.rmax = max(r.rmax, r.sum + l.rmax);
}

Node ask(int u, int l, int r)
{
    if (in(u, l, r)) return tree[u];
    if (out(u, l, r)) return Node();
    if (tree[lson(u)].r >= l && tree[lson(u)].r < r) // 如果查询区间跨越了左右子节点
    {
        Node res;
        pushup(res, ask(lson(u), l, r), ask(rson(u), l, r)); // 合并信息
        return res;
    }
    else if (tree[lson(u)].r>=r) return ask(lson(u), l, r); // 查询区间完全在左子节点
    else return ask(rson(u), l, r); // 查询区间完全在右子节点
}

void update(int u, int p, int s)
{
    // 找到目标叶子节点
    if(tree[u].l == p && tree[u].r == p) {tree[u].sum = tree[u].max = tree[u].lmax = tree[u].rmax = a[p] = s; return;}
    if(out(u, p, p)) return; // 不在当前节点区间内
    // 递归更新子节点
    if(tree[lson(u)].r >= p) update(lson(u), p, s);
    if(tree[rson(u)].l <= p) update(rson(u), p, s);
    // 更新当前节点信息
    pushup(tree[u], tree[lson(u)], tree[rson(u)]);
}

void build(int u, int l, int r)
{
    tree[u].l = l;
    tree[u].r = r;
    if(l == r) {tree[u].sum = tree[u].max = tree[u].lmax = tree[u].rmax = a[l]; return;} // 叶子
    build(lson(u), l, mid);
    build(rson(u), mid+1, r);
    pushup(tree[u], tree[u << 1], tree[u << 1 | 1]);
}

signed main()
{
    cin >> n >> m;
    for(int i=1; i<=n; i++) cin >> a[i];
    build(1, 1, n);

    for(int i=1; i<=m; i++)
    {
        int opt, a, b, p, s;
        cin >> opt;
        if(opt == 1)
        {
            cin >> a >> b; if(a > b) swap(a, b);
            cout << ask(1, a, b).max << endl;
        }
        else if(opt == 2) {cin >> p >> s; update(1, p, s);}
    }

    return 0;
}
