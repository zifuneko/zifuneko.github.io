#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e6+5;
int c[MAX], v[MAX], f[MAX], t[MAX];
int main()
{
	// freopen("interval3.in", "r", stdin);
	// freopen("interval.out", "w", stdout);
	int n; cin >> n;
	for(int i=1; i<=n; i++) cin >> c[i], t[c[i]] ++;
	for(int i=1; i<=n; i++) cin >> v[i];
	for(int i=1; i<=n; i++) cin >> f[i];
	
	int ans = 0x3f3f3f3f;
	for(int i=1; i<=n; i++)
	{
		unordered_map<int, int> m;
		for(int j=i; j<=n; j++)
		{
			m[c[j]] += 1;
			int flag = 0;
			for(const auto& s : m)
				if(t[s.first] > s.second)
					{flag = 1; break;}
			if(flag == 1) continue;
			int sum = 0;
			for(int k=i; k<=j; k++)
				sum += v[k] * f[k - i + 1];
			ans = min(ans, sum);
		}
	}
	cout << ans;

	return 0;
}