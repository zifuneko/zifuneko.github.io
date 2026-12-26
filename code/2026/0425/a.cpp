
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5 + 5;
const int MOD = 1e9 + 7;
vector<int> e[MAX];
int p[MAX], d[MAX], n;

void dfs1(int u, int fa) {
	for(int v : e[u])
		if(v != fa) dfs1(v, u), d[u] += d[v];
	d[u]++;
}

vector<int> ans;
void dfs2(int u, int fa) {
	for(int v : e[u])
		if(v != fa) 
			ans.push_back(d[v] * (n - d[v])), dfs2(v, u);
}

signed main()
{
	int T; cin >> T;
	while(T--)
	{
		cin >> n;
		for(int i = 1; i < n; i++)
		{
			int u, v;
			cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		int m; cin >> m;
		for(int i = 1; i <= m; i++)
			cin >> p[i];
		sort(p + 1, p + m + 1, greater<int>());
		dfs1(1, 0); dfs2(1, 0);
		sort(ans.begin(), ans.end(), greater<int>());
		int i = 0, tol = 0;

		if(n - 1 < m)
		{
			tol = ans[0];
			for(int i = 1; i <= m - n + 2; i++)
				tol = (tol * p[i]) % MOD;
			int j = m - n + 2;
			for(int i = 1; i < n - 1; i++) {
				j++;
				tol += ans[i] * p[j];
				tol %= MOD;
			}
			// cout << "sum: " << sum << ' ';
		}
		else
		{
			for(int t : ans) {
				i++;
				if(i <= m) tol += t * p[i];
				else tol += t;
				tol %= MOD;
			}
		}
		cout << tol << endl;
		// for(int t : ans) cout << t << ' ';
		// cout << endl;
		for(int i = 0; i <= n; i++) e[i].clear();
		memset(p, 0, sizeof(p));
		memset(d, 0, sizeof(d));
		ans.clear();
	}

	return 0;
}