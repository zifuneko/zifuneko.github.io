#include<bits/stdc++.h>
using namespace std;
const int MOD = 998244353;
int op[5005];
int main()
{
	// freopen("permutation.in", "r", stdin);
	// freopen("permutation.out", "w", stdout);
	int n, ans = 0; cin >> n;
	for(int i=1; i<=n; i++) cin >> op[i];
	vector<int> p;
	for(int i=1; i<=n; i++) p.push_back(i);
	do
	{
		int flag = 0;
		for(int i=1; i<=n; i++)
		{
			
			if(op[i] == 0)
				for(int j=1; j<i; j++)
					if(p[i-1] >= p[j-1]) {flag = 1; break;}
			if(op[i] == 1)
				for(int j=1; j<i; j++)
					if(p[i-1] <= p[j-1]) {flag = 1; break;}
			if(op[i] == 2)
				for(int j=i+1; j<=n; j++)
					if(p[i-1] >= p[j-1]) {flag = 1; break;}
			if(op[i] == 3)
				for(int j=i+1; j<=n; j++)
					if(p[i-1] <= p[j-1]) {flag = 1; break;}
			if(flag == 1) break;
		}
		if(flag == 1) continue;
		ans ++; ans %= MOD;
		// for(auto t : p) cout <<t << ' '; cout <<endl;
	}
	while(next_permutation(p.begin(), p.end()));
	cout << ans;
	return 0;
}