#include<bits/stdc++.h>
using namespace std;

const int MAX = 1005;
const int INF = 0x3f3f3f3f;
int n, m, a[MAX], b[MAX];

int dfs(int l, int r)
{
	if(l == r) return 0;
	int res = INF;
	for(int i=1; i<=m; i++)
	{
		cout << i << ' ';
		if(l + a[i] - 1 <= r) // right
		{
			int s1 = dfs(l, l + a[i] - 1);
			int s2 = dfs(l+a[i], r);
			if(s1 < INF && s2 < INF)
				res = min(res, b[i] + max(s1, s2));
		}
		if(r - a[i] + 1 >= l) // left
		{
			int s1 = dfs(l, r - a[i]);
			int s2 = dfs(r - a[i] + 1, r);
			if(s1 < INF && s2 < INF)
				res = min(res, b[i] + max(s1, s2));
		}
	}
	return res;
}

void solve()
{
	cin >> n >> m;
	for(int i=1; i<=m; i++) cin >> a[i];
	for(int i=1; i<=m; i++) cin >> b[i];
	int ans = dfs(1, n);
	if(ans == INF) cout << -1 << endl;
	else cout << ans << endl;
}

int main()
{
	// freopen("guess1.in", "r", stdin);
	int c, T;
	cin >> c >> T;
	while(T--) solve();

	return 0;
}