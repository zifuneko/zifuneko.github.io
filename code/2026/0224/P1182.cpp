
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5+5;
int n, m, a[MAX], q[MAX], maxn;

int check(int k)
{
	int sum = 0, ans = 1;
	for(int i = 1; i <= n; i ++)
	{
		if(sum + a[i] > k) sum = a[i], ans ++;
		else sum += a[i];
	}
	return ans;
}

int ef()
{
	// 二分这一段的最大值
	int l = maxn, r = q[n];
	while(l < r)
	{
		int mid = (l + r) >> 1;
		if(check(mid) > m) l = mid + 1;
		else r = mid;
	}
	return l;
}

signed main()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i++) 
		cin >> a[i], 
		maxn = max(maxn, a[i]),
		q[i] = q[i - 1] + a[i];
	cout << ef() << endl;

	return 0;
}