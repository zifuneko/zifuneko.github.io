#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MOD = 998244353;
const int MAX = 1e3+5;
int a[MAX], n;

int sm(int x, int y) {return x & (~y);}

int ans = 0, vis[10];
void dfs(int l, int r, int s, int dep)
{
	ans = max(ans, s) % MOD;
	for(int i=l; i<=r; i++)
	{
		if(!vis[i])
		{
			vis[i] = 1;
			if(dep == 1) dfs(l, r, a[i], dep+1);
			else 
			{
				dfs(l, r, sm(s, a[i]), dep+1);
				dfs(l, r, sm(a[i], s), dep+1);
			}
			vis[i] = 0;
		}
	}
}

signed main()
{
	cin >> n;
	for(int i=1; i<=n; i++)
		cin >> a[i];

	int ss=0;
	for(int i=1; i<=n; i++)
		for(int j=i; j<=n; j++)
		{
			dfs(i, j, 0, 1);
			ss += ans;
			memset(vis, 0, sizeof(vis));
			ans = 0;
		}
	cout << ss << endl;
	return 0;
}