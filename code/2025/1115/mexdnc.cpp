#include<bits/stdc++.h>
using namespace std;

#define int long long
void solve()
{
	int n, q;
	scanf("%lld%lld", &n, &q);
	map<int, int> cnt;
	for(int i=1; i<=n; i++)
	{
		int a, b;
		scanf("%lld%lld", &a, &b);
		cnt[a] = b;
	}

	vector<int> lim;
	int mn = 0x3f3f3f3f3f3f3f3f;
	for(int x=0; ; x++)
		if(cnt.count(x))
			mn = min(mn, cnt[x]),
			lim.push_back(mn);
		else break;

	if(lim.size() == 0)
	{
		while(q--)
		{
			int m; scanf("%lld", &m);
			if(m == 1) printf("1\n");
			else printf("-1\n");
		}
		return;
	}

	// for(auto t : lim) cout << t << ' ';
	// cout << "size:" << lim.size() << endl;
	while(q--)
	{
		int m; scanf("%lld", &m);
		if(m == 0) printf("-1\n");
		else
		{
			int used=0; int j=0;
			for(int i=lim.size()-1; i>=0; i--)
			{
				j = i+1; 
				// cout << "*i:" << i << " used:" << used << " lim:" << lim[i] << " j:" << j << " m:" << m << endl;
				int l = lim[i] - used;
				if(l <= 0) continue;
				if(m == 0) break;
				if(l * j <= m) used += l, m -= l * j;
				else used += m / j, m -= j * (m / j);
				// cout << "+i:" <<  i << " used:" << used << " lim:" << lim[i] << " j:" << j << " m:" << m << " l:" << l << endl;
			}
			if(m) printf("-1\n");
			else printf("%lld\n", used);
		}
	}
}

signed main()
{
	// freopen("mexdnc.in", "r", stdin);
	// freopen("mexdnc.out", "w", stdout);
	int T; cin >> T;
	while(T--) solve();

	return 0;
}