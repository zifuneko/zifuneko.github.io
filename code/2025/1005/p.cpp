#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2e5+5;

vector<pair<int ,int>> g[N];
int n, fa[N], dis[N];
void dfs1(int u,int p)
{
	fa[u] = p;
	for(auto [v,w] : g[u]){
		if(v == p) continue;
		dis[v] = dis[u] + w;
		dfs1(v,u);
	}
}

auto diameter()
{
	dfs1(1,0);
	int u = 1;
	for(int i = 1; i <= n; i++)
		if(dis[i] > dis[u]) u = i;
	memset(dis, 0, sizeof(dis));

	dfs1(u, 0);
	int v = 1;
	for(int i = 1; i <= n; i++)
		if(dis[i] > dis[v])
			v = i;
	return make_pair(u,v);
}

bool vis[N]; int max_dis, dis2[N];
void dfs2(int u, int p){
	max_dis = max(max_dis, dis2[u]);
	for(auto [v,w] : g[u]){
		if(vis[v] || v == p) continue;
		dis2[v] = dis2[u] + w;
		dfs2(v,u);
	}
}

signed main(){
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for(int i = 1; i <= n; i++){
		int u, v, w;
		cin >> u >> v >> w;
		g[u].emplace_back(v, w);
		g[v].emplace_back(u, w);
	}

	auto [u, v] = diameter();
	auto d = dis[v];
	cout << d << '\n';
	for(int i = v; i; i = fa[i]) vis[i] = true;

	int l = -1, r = -1;
	for(int i = v; i; i = fa[i]){
		max_dis = 0;
		dfs2(i,0);
		if(max_dis + dis[i] == d) r = i;
		if(max_dis + d - dis[i] == d) {l = i; break;}
	}
	int cnt = 0;
	for(int i = r; i != l; i = fa[i]) cnt++;
	cout << cnt << '\n';

    return 0;
}