#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5+5;
const int INF = 1e18;
int n, tot, root;
int treap[MAX][2], val[MAX], siz[MAX], cnt[MAX];
unsigned int priority[MAX];  
mt19937 rng(time(0));

int New(int v)
{
	++tot;
	val[tot] = v;
	priority[tot] = rng();
	siz[tot] = 1;
	cnt[tot] = 1;
	return tot;
}

void pushup(int id) { siz[id] = siz[treap[id][0]] + siz[treap[id][1]] + cnt[id]; }
void build() { root = New(-INF), treap[root][1] = New(INF); pushup(root); }
void rotate(int &id, int d)
{
	int tmp = treap[id][d ^ 1];
	treap[id][d ^ 1] = treap[tmp][d];
	treap[tmp][d] = id;	
	id = tmp;
	pushup(treap[id][d]);
	pushup(id);
}

void insert(int &id, int v)
{
	if(!id) { id = New(v); return; }
	if(v == val[id]) cnt[id]++;
	else
	{
		int d = v < val[id] ? 0 : 1;
		insert(treap[id][d], v);
		if(priority[id] < priority[treap[id][d]]) rotate(id, d ^ 1);
	}
	pushup(id);
}

void remove(int &id, int v)
{
	if(!id) return;
	if(v == val[id])
	{
		if(cnt[id] > 1) { cnt[id]--; pushup(id); return; }
		if(treap[id][0] || treap[id][1])
		{
			if(!treap[id][1] || priority[treap[id][0]] > priority[treap[id][1]])
				rotate(id, 1), remove(treap[id][1], v);
			else rotate(id, 0), remove(treap[id][0], v);
			pushup(id);
		}
		else id = 0;
		return;
	}
	v < val[id] ? remove(treap[id][0], v) : remove(treap[id][1], v);
	pushup(id);
}

int get_rank(int id, int v)
{
	if(!id) return 1;
	if(v == val[id]) return siz[treap[id][0]] + 1;
	else if(v < val[id]) return get_rank(treap[id][0], v);
	else return siz[treap[id][0]] + cnt[id] + get_rank(treap[id][1], v);
}

int get_val(int id, int rank)
{
	if(!id) return INF;
	if(rank <= siz[treap[id][0]]) return get_val(treap[id][0], rank);
	else if(rank <= siz[treap[id][0]] + cnt[id]) return val[id];
	else return get_val(treap[id][1], rank - siz[treap[id][0]] - cnt[id]);
} 

int get_pre(int v)
{
	int id = root, pre = -INF;
	while(id)
		if(val[id] < v) pre = val[id], id = treap[id][1];
		else id = treap[id][0];
	return pre;
}

int get_next(int v)
{
	int id = root, next = INF;
	while(id)
		if(val[id] > v) next = val[id], id = treap[id][0];
		else id = treap[id][1];
	return next;
}

signed main()
{
	build();
	cin >> n;
	for(int i = 1; i <= n; i++)
	{
		int cmd, x; cin >> cmd >> x;
		if(cmd == 1) insert(root, x);
		else if(cmd == 2) remove(root, x);
		else if(cmd == 3) cout << get_rank(root, x) - 1 << endl;
		else if(cmd == 4) cout << get_val(root, x + 1) << endl;
		else if(cmd == 5) cout << get_pre(x) << endl;
		else if(cmd == 6) cout << get_next(x) << endl;
	}
	return 0;

}