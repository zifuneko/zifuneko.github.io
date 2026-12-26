#include<bits/stdc++.h>
using namespace std;

#define int long long
struct Node{int t, b;};
Node a[(int)3e5+5];
priority_queue<int, vector<int>, greater<int>> q;

signed main()
{
	int n, k; cin >> n >> k;
	for(int i=1; i<=n; i++)
	{
		int t, b; cin >> t >> b;
		a[i] = {t, b};
	}
	sort(a+1, a+n+1, [](Node x, Node y) {return x.b > y.b;});
	int ans = 0, sum = 0;
	for(int i=1; i<=n; i++)
	{
		ans = max(ans, (sum + a[i].t) * a[i].b);
		sum += a[i].t;
		q.push(a[i].t);
		if(q.size() >= k) sum -= q.top(), q.pop();
	}
	cout << ans;
	return 0;
}