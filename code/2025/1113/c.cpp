#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 1e6+5;
const int INF = -1e18;
#define lson(x) (x << 1)
#define rson(x) (x << 1 | 1)

int n, m, val[MAX];
struct Segment_Tree
{
	int l, r;
	long long val, tag, f;
}
tree[MAX << 2];

inline bool out(int u, int l, int r) {if(tree[u].l > r || tree[u].r < l) return 1; return 0;}
inline bool in(int u, int l, int r) {if(tree[u].l >= l && tree[u].r <= r) return 1; return 0;}
inline void pushup(int u) {if(tree[u].l != tree[u].r) tree[u].val = max(tree[lson(u)].val, tree[rson(u)].val);}

inline void pushdown(int u)
{
	if(tree[u].f != INF)
		tree[lson(u)].f = tree[u].f, tree[lson(u)].val = tree[u].f, tree[lson(u)].tag = 0, 
		tree[rson(u)].f = tree[u].f, tree[rson(u)].val = tree[u].f, tree[rson(u)].tag = 0,
		tree[u].f = INF;
	if(tree[u].tag)
		tree[lson(u)].tag += tree[u].tag, tree[lson(u)].val += tree[u].tag,
		tree[rson(u)].tag += tree[u].tag, tree[rson(u)].val += tree[u].tag,
		tree[u].tag = 0;
}

long long query(int u, int l, int r)
{
	if(out(u, l, r)) return INF;
	if(in(u, l, r)) return tree[u].val;
	pushdown(u);
	return max(query(lson(u), l, r), query(rson(u), l, r));
}

void modify(int u, int l, int r, int x, int op)
{
	if(out(u, l, r)) return ;
	if(in(u, l, r))
		if(op == 2) tree[u].tag += x, tree[u].val += x;
		else tree[u].f = x, tree[u].val = x, tree[u].tag = 0;
	else
	{
		pushdown(u);
		modify(lson(u), l, r, x, op);
		modify(rson(u), l, r, x, op);
		pushup(u);
	}
}

void build(int u, int l, int r)
{
	tree[u].l = l;
	tree[u].r = r;
	tree[u].f = INF;
	if(l == r) {tree[u].val = val[l]; return;}

	int mid = (l + r) >> 1;
	build(lson(u), l, mid);
	build(rson(u), mid+1, r);
	pushup(u);
}

signed main()
{
	cin.tie(0)->ios::sync_with_stdio(false);
    cin >> n >> m;
    for(int i=1; i<=n; i++) cin >> val[i];
    build(1, 1, n);

    while(m--)
    {
        int x, y, op, k;
        cin >> op;
        if(op == 1 || op == 2) {cin >> x >> y >> k; modify(1, x, y, k, op);}
        else {cin >> x >> y; cout << query(1, x, y) << endl;}
    }

    return 0;
}