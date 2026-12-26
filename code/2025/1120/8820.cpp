#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAX = 2e5+5;
const int INF = 0x3f3f3f3f3f3f3f3f;
int val[MAX], n, Q, k, vis[MAX];
vector<int> g[MAX];

int ans = INF;
void dfs(int u, int t, int ki, int s)
{
	// cout << u << ' ' <<t << ' ' << ki << ' ' <<s <<endl;
	if(u == t) {ans = min(ans, s); return;}
	if(s >= ans) return;
	if(ki < 0) return; 
	for(auto v : g[u])
		if(!vis[v])
		{
			vis[v] = 1;
			if(ki > 0) dfs(v, t, ki-1, s);
			dfs(v, t, k-1, s + val[v]);
			vis[v] = 0;
		}

}

int fa[MAX][35], dep[MAX], sum[MAX];
void dfs_lca(int u, int f, int d)
{
	fa[u][0] = f;
	dep[u] = d;
	sum[u] = sum[f] + val[u];
	for(int i=1; i<=30; i++) fa[u][i] = fa[fa[u][i-1]][i-1];
	for(auto t : g[u])
		if(t != f) dfs_lca(t, u, d+1);
}

// int up(int x, int h)
// {
// 	int i=0; while(h) {if(h & 1) x = fa[x][i]; h>>=1; i++;}
// 	return x;
// }

int up(int x, int h)
{
    int i=0;
    while(h)
    {
        if(h & 1) x = fa[x][i];
        h >>= 1;
        i++;
    }
    return x;
}

int LCA(int a, int b)
{
	if(dep[a] < dep[b]) swap(a, b);
	for(int i=19; i>=0; i--)
		if(dep[a] - (1<<i) >= dep[b])
			a = fa[a][i];
	if(a == b) return a;

	for(int i=30; i>=0; i--)
		if(fa[a][i] != fa[b][i])
			a = fa[a][i],
			b = fa[b][i];

	return fa[a][0];
}

signed main()
{
	// freopen("transmit2.in", "r", stdin);
	cin >> n >> Q >> k;
	for(int i=1; i<=n; i++) cin >> val[i];
	for(int i=1; i<n; i++)
	{
		int a, b;
		cin >> a >> b;
		g[a].push_back(b);
		g[b].push_back(a);
	}
	
	if(k == 1)
	{
		dfs_lca(1, 0, 0);
		while(Q--)
		{
			int s, t;
			cin >>s >> t;
			int l = LCA(s, t);
			cout << sum[s] + sum[t] - sum[l] * 2 + val[l] << endl;
			// cout << l << ' ' << sum[s] << ' ' <<sum[t] << ' ' << sum[l] <<endl;
		}
	}
	else
	{
		while(Q--)
		{
			int s, t;
			cin >> s >> t;
			vis[s] = 1;
			dfs(s, t, k, val[s] + val[t]);
			cout << ans << endl;
			ans = INF;
			memset(vis, 0, sizeof(vis));
		}
	}
	return 0;
}


/*
7 3 1
1 2 3 4 5 6 7
1 2
1 3
2 4
2 5
3 6
3 7
4 7
5 6
1 2
*/