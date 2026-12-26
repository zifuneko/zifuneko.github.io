#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5+5;
struct Node{int l,r; long long s, tag; long long s1, s2, s3, s4, c1, c2, c3, c4;} tree[4*MAX];
int a[MAX]; // , f[MAX]

int lson(int x) {return x << 1;} // left son
int rson(int x) {return x << 1|1;} // right son
// 判断区间是否不相交
bool out(int u, int l, int r) {if(tree[u].l > r || tree[u].r < l) return 1; return 0;}
// 判断[l,r]是否包含u
bool in(int u, int l, int r) {if(tree[u].l >= l && tree[u].r <= r) return 1; return 0;}
// 给节点打tag
void maketag(int u, int x) {if(tree[u].l < tree[u].r) tree[u].tag += x; tree[u].s += (tree[u].r - tree[u].l + 1) * x;}
// 下放操作（下放懒标记）
void pushdown(int u)
{
    if(tree[u].tag == 0) return;
    maketag(lson(u), tree[u].tag);
    maketag(rson(u), tree[u].tag);
    tree[u].tag = 0;
}
// 从子节点汇集信息，更新节点u
void pushup(int u) {if(tree[u].l == tree[u].r) return; tree[u].s = tree[lson(u)].s + tree[rson(u)].s;}
// 更新节点u与[l,r]相交的部分
void update(int u, int l, int r, int x)
{
    if(out(u, l, r)) return;
    if(in(u, l, r)) maketag(u, x);
    else
    {
        pushdown(u);
        update(lson(u), l, r, x);
        update(rson(u), l, r, x);
        pushup(u);
    }
}

long long f(int x)
{
    if(x % 4 == 0) return x;
    if(x % 4 == 1) return 1;
    if(x % 4 == 2) return x+1;
    if(x % 4 == 3) return 0;
    return 0;
}

// 节点u的[l,r]区间的相交部分的和是多少
long long ask(int u, int l, int r)
{
    if(out(u, l, r)) return 0;
//    if(in(u, l, r)) return f[tree[u].s];
    if(tree[u].l == tree[u].r) return f(tree[u].s);
    pushdown(u);
    return ask(lson(u), l, r) + ask(rson(u), l, r);
}

// 将[l,r]范围建立在节点u上
void build(int u, int l, int r)
{
    tree[u].l = l;
    tree[u].r = r;
    if(l == r) {tree[u].s = a[l]; return;}
    int mid=(l+r)/2;
    build(lson(u), l, mid);
    build(rson(u), mid+1, r);
    pushup(u);
}

//void init()
//{
//    f[1] = 1;
//    for(int i=2; i<=MAX; i++)
//    {
//        f[i] = f[i-1] ^ i;
//    }
//}

int main()
{
	int n,m;
	cin >> n >> m;
	for(int i=1;i<=n;i++) cin >> a[i];
	build(1, 1, n);
//    init();
	for(int i=1;i<=m;i++)
	{
		int opt, x, y, k;
		cin >> opt;
		if(opt == 1)
		{
			cin >> x >> y >> k;
			update(1, x, y, k);
		}
		else if(opt == 2)
		{
			cin >> x >> y;
			cout << ask(1, x, y) << endl;
		}
	}
	return 0;
}
