#include<bits/stdc++.h>
#define int long long
using namespace std;
cosnt int MAX = 1e5+5;

signed main()
{
	int n, m;
	int a[MAX], b[MAX];
	for(int i=1; i<=n; i++) cin >> a[i];
	for(int i=1; i<=m; i++) cin >> b[i];
	sort(a.begin(), a.end());
	sort(b+1, b+m+1, greater<int>())
	for(auto it=mp.begin(); it!=mp.end(); ++it)
		b.push_back((Edge){it->first, it->second});
	sort(b.begin(), b.end(), cmp);

	if(a.size() < b.size()) cout << -1, exit(0);
	int ans = 0, i = 0; for(auto t : b) ans += t.num * a[i++];	
	cout << ans;
	return 0;

}