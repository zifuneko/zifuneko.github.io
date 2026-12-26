#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 1e5+5;
struct Seg
{
	int l, r;
	long long tag, v;
}
d[MAX << 2];

int n, m, val[MAX];
int ls(int x) {return x << 1;}
int rs(int x) {return x << 1 | 1;}
bool out(int u, int l, int r) {if(d[u].l > r || d[u].r < l) return 1; return 0;}
bool in(int u, int l, int r) {if(d[u].l >= l && d[u].r <= r) return 1; return 0;}
void pushup(int u) {if(d[u].l != d[u].r) d[u].v = d[ls(u)].v + d[rs(u)].v;}
void pushdown(int u)
{
	if(d[u].l == d[u].r) return;
	if(d[u].tag)
	{
		d[ls(u)].tag += d[u].tag;
		d[ls(u)].v += (d[ls(u)].r - d[ls(u)].l + 1) * d[u].tag;
		d[rs(u)].tag += d[u].tag;
		d[rs(u)].v += (d[rs(u)].r - d[rs(u)].l + 1) * d[u].tag;
		d[u].tag = 0;
	}
}

int query(int u, int l, int r)
{
	if(in(u, l, r)) return d[u].v;
	if(out(u, l, r)) return 0;
	pushdown(u);
	return query(ls(u), l, r) + query(rs(u), l, r);
}

void modify(int u, int l, int r, int x)
{
	if(out(u, l, r)) return;
	if(in(u, l, r))
		d[u].tag += x,
		d[u].v += (d[u].r - d[u].l + 1) * x;
	else
	{
		pushdown(u);
		modify(ls(u), l, r, x);
		modify(rs(u), l, r, x);
		pushup(u);
	}
}

void build(int u, int l, int r)
{
	d[u].l = l;
	d[u].r = r;
	if(l == r) {d[u].v = val[l]; return;}

	int mid = (l + r) >> 1;
	build(ls(u), l, mid);
	build(rs(u), mid+1, r);
	pushup(u);
}

signed main()
{
	int n, m; cin >> n >> m;
	for(int i=1; i<=n; i++) cin >> val[i];
	build(1, 1, n);
	while(m--)
	{
		int op, x, y, k; cin >> op;
		if(op == 1) cin >> x >> y >> k, modify(1, x, y, k);
		else cin >> x >> y, cout << query(1, x, y) << endl;
	}
}