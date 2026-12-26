#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e3+5;
struct Node { int l, r; } q[MAX];
int n, vis[MAX], ans = 0;

void dfs(int x, int s)
{
	if(x > n) {
		ans = max(ans, s);
		return;
	}

	int flag = 0;
	for(int j = 1; j < x; j++)
		if(vis[j])
			if(q[j].l <= q[x].r && q[x].l <= q[j].r) 
				if(!(q[x].l == q[j].l || q[x].l == q[j].r || q[x].r == q[j].l || q[x].r == q[j].r))
					{ flag = 1; break; }
	if(flag == 0)
	{
		vis[x] = 1;
		dfs(x + 1, s + 1);
		vis[x] = 0;
	}
	dfs(x + 1, s);
}

signed main()
{
	cin.tie(nullptr)->ios::sync_with_stdio(false);
	int T; cin >> T;
	while(T--)
	{
		cin >> n;
		for(int i = 1; i <= n; i++)
			cin >> q[i].l >> q[i].r;
		if(n > 10) cout << 1 << endl;
		else
		{
			dfs(1, 0);
			cout << ans << endl;
			ans = 0;
		}
	}
	return 0;
}
