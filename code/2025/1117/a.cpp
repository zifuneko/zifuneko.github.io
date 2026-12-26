#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 1e5+5;
struct Segment_Tree{
	int l, r;
	int tag, val;
}tree[MAX << 2];
int n, m, val[MAX];

inline int ls(int x) {return x << 1;}
inline int rs(int x) {return x << 1 | 1;}
inline bool in(int u, int l, int r) {if(tree[u].l >= l && tree[u].r <= r) return 1; return 0;}
inline bool out(int u, int l, int r) {if(tree[u].l > r || tree[u].r < l) return 1; return 0;}
inline void pushup(int u) {if(tree[u].l != tree[u].r) tree[u].val = tree[ls(u)].val + tree[rs(u)].val;} // *

inline void pushdown(int u)
{
	if(tree[u].l == tree[u].r) return;
	if(tree[u].tag)
	{
		tree[ls(u)].tag += tree[u].tag;
		tree[ls(u)].val += (tree[ls(u)].r - tree[ls(u)].l + 1) * tree[u].tag;
		tree[rs(u)].tag += tree[u].tag;
		tree[rs(u)].val += (tree[rs(u)].r - tree[rs(u)].l + 1) * tree[u].tag;
		tree[u].tag = 0;
	}
}

int query(int u, int l, int r)
{
	if(in(u, l, r)) return tree[u].val;
	if(out(u, l, r)) return 0;

	pushdown(u);
	return query(ls(u), l, r) + query(rs(u), l, r);
}

void modify(int u, int l, int r, int x)
{
	if(out(u, l, r)) return;
	if(in(u, l, r)) tree[u].tag += x, tree[u].val += (tree[u].r - tree[u].l + 1) * x; 
	else // *
	{
		pushdown(u);
		modify(ls(u), l, r, x);
		modify(rs(u), l, r, x);
		pushup(u);
	}
}

void build(int u, int l, int r)
{
	tree[u].l = l;
	tree[u].r = r;
	if(l == r) {tree[u].val = val[l]; return;}
	int mid = (l + r) >> 1;
	build(ls(u), l, mid);
	build(rs(u), mid+1, r);
	pushup(u);
}

signed main()
{
    cin >> n >> m;
    for(int i=1; i<=n; i++) cin >> val[i];
    build(1, 1, n);

    while(m--)
    {
        int x, y, op, k;
        cin >> op;
        if(op == 1) {cin >> x >> y >> k; modify(1, x, y, k);}
        else {cin >> x >> y; cout << query(1, x, y) << endl;}
    }

    return 0;
}