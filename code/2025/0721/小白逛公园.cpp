#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 5e5+5;
const int INF = 5e8;
int a[MAX];

/*
max 最大连续字段和
lmax 包含最左侧节点的最大字段和
ramx 包含最右侧节点的最大字段和
sum [l, r]中所有节点和

tree[x].max =
max{
    tree[lson].max,
    tree[rson].max,
    tree[lson].rmax + tree[rson].lmax
}

tree[x].lmax =
max{
    tree[lson].lmax,
    tree[lson].sum + tree[rson].lmax
}

tree[x].rmax =
max{
    tree[rson].rmax,
    tree[rson].sum + tree[lson].rmax
}
*/

struct Node{int l, r; long long max, lmax, rmax, sum;};
Node tree[4*MAX];

int lson(int x) {return x<<1;}
int rson(int x) {return x<<1|1;}

bool out(int u, int l, int r)
{
    if(tree[u].l > r || tree[u].r < l) return 1;
    return 0;
}

bool in(int u, int l, int r)
{
    if(tree[u].l >= l && tree[u].r <= r) return 1;
    return 0;
}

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
    if (tree[lson(u)].r>=l && tree[lson(u)].r<r) // 如果查询区间跨越了左右子节点
    {
        Node res;
        pushup(res, ask(lson(u), l, r), ask(rson(u), l, r));
        return res;
    }
    else if (tree[lson(u)].r>=r) return ask(lson(u), l, r); // 查询区间完全在左子节点
    else return ask(rson(u), l, r); // 查询区间完全在右子节点
}

void update(int u, int p, int s)
{
    if(tree[u].l == p && tree[u].r == p)
    {
        tree[u].sum = tree[u].max = tree[u].lmax = tree[u].rmax = a[p] = s;
        return;
    }
    if(tree[u].l>p || tree[u].r<p) return;
    if(tree[lson(u)].r >= p) update(lson(u), p, s);
    if(tree[rson(u)].l <= p) update(rson(u), p, s);
    pushup(tree[u], tree[lson(u)], tree[rson(u)]);

}

void build(int u, int l, int r)
{
    tree[u].l = l;
    tree[u].r = r;
    if(l == r) {tree[u].sum = tree[u].max = tree[u].lmax = tree[u].rmax = a[l]; return;}
    int mid = (l+r) / 2;
    build(lson(u), l, mid);
    build(rson(u), mid+1, r);
    pushup(tree[u], tree[u*2], tree[u*2+1]);
}

signed main()
{
    int n,m;
    cin >> n >> m;
    for(int i=1; i<=n; i++) cin >> a[i];
    build(1, 1, n);

    for(int i=1; i<=m; i++)
    {
        int opt, a, b, p, s;
        cin >> opt;
        if(opt == 1)
        {
            cin >> a >> b;
            if (a>b) swap(a, b);
            cout << ask(1, a, b).max << endl;

        }
        else if(opt == 2)
        {
            cin >> p >> s;
            update(1, p, s);
        }
    }
    return 0;
}
