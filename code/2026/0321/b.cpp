#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5 + 5;
int n, m, deg[MAX], vis[MAX];
struct Edge { int u, v; } e[2 * MAX];
vector<int> edge[MAX];

int find()
{
	for(int i = 1; i <= m; i++)
		++deg[e[i].u], ++deg[e[i].v];

	int ans = 0;
	for(int i = 1; i <= m; i++) {
		auto [u, v] = e[i];
		if(deg[u] < deg[v] || (deg[u] == deg[v] && u > v)) swap(u, v);
		edge[u].push_back(v);
	}

	for(int u = 1; u <= n; u++) {
		for(auto v : edge[u]) vis[v] = u;

		for(auto v : edge[u]) 
			for(auto w : edge[v])
				if(vis[w] == u) ans++;
	}
	return ans;
}

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    
    cin >> n >> m;
    for (int i = 1; i <= m; i++)
        cin >> e[i].u >> e[i].v;
    cout << find() << endl;
    return 0;
}