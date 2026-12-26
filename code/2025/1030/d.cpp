#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAX = 1e7+5;
const int LIM = 1e9;
#define mid ((l + r) >> 1)

int n, op, x, y, cnt=1;
struct Seg_tree {int num, l, r;} tree[MAX];
inline int ls(int u) {return(tree[u].l != 0 ? tree[u].l : tree[u].l = ++cnt);}
inline int rs(int u) {return(tree[u].r != 0 ? tree[u].r : tree[u].r = ++cnt);}
void pushup(int u) {tree[u].num = tree[ls(u)].num + tree[rs(u)].num;}

int query(int u, int l, int r, int ranked)
{
    if(l == r) return r;
    if(tree[ls(u)].num >= ranked) return query(ls(u), l, mid, ranked);
    else return query(rs(u), mid+1, r, ranked - tree[ls(u)].num);
}

void modify(int u, int l, int r, int pos)
{
    if(l == r) {tree[u].num += 1; return;}
    if(pos <= mid) modify(ls(u), l, mid, pos);
    if(mid < pos) modify(rs(u), mid+1, r, pos);
    pushup(u);
}

signed main()
{
    ios::sync_with_stdio(false);

    cin >> n;
    for(int i = 1; i<=n; i++)
    {
        int op, l, r, k;
        cin >> op;
        if(op == 1) cin >> l >> r >> k, modify(1, l, r, k);
        else cin >> l >> r, cout << query(1, l, r, mid) << endl;
    }
    return 0;
}

