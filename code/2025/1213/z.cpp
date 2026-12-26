#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 10005;
bool vis[MAX], t[MAX]; 
int res[MAX], n, m, d, p[MAX], c[MAX], k[MAX];
vector<int> edge[MAX];

// 增廣路尋找算法 O(n + m)
bool match(int u)
{
	if (vis[u] == true) return false; vis[u] = true;
	for(auto v : edge[u])
		if(res[v] == -1 || match(res[v]) == true)
			{ res[v] = u; return true; }
	return false;
}

signed main()
{
	cin >> n >> m;
	for(int i=1; i<=n; i++) cin >> p[i];
	for(int i=1; i<=n; i++) cin >> c[i];

	cin >> d;
	for(int i=1; i<=d; i++) cin >> k[i], t[k[i]] = 1;
	for(int i=1; i<=n; i++)
		if(t[i] == 0)
			edge[p[i]].push_back(c[i] + m),
			edge[c[i] + m].push_back(p[i]);
	int ans[MAX]; 
	memset(res, -1, sizeof(res));
	memset(ans, 0, sizeof(ans));
	for(int i=d; i>=1; i--)
	{
        for (int j = ans[i+1]; j<=m; j++)
        {
            memset(vis, 0, sizeof(vis));
            if (!match(j)) { ans[i] = j; break; }
        }
		edge[p[k[i]]].push_back(c[k[i]] + m);
		edge[c[k[i]] + m].push_back(p[k[i]]);
	}
	for(int i=1; i<=d; i++) cout << ans[i] << endl;
	return 0;
}