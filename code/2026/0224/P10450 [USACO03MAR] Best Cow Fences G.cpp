
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5+5;
int n, L, a[MAX], sum[MAX], maxn;

int check(int k)
{
	for(int i = 1; i <= n; i++)
		sum[i] = sum[i - 1] + a[i] - k;
	int min_pre = 0;
	for(int j = L; j <= n; j++)
	{
		min_pre = min(min_pre, sum[j - L]);
		if(sum[j] - min_pre >= 0) return 1;
	}
	return 0;
}

int ef()
{
	// 二分这一段的最大值
	int l = 1, r = maxn;
	while(l < r)
	{
		int mid = (l + r + 1) >> 1;
		if(check(mid)) l = mid;
		else r = mid - 1;
	}
	return l;
}

signed main()
{
	cin >> n >> L;
	for(int i = 1; i <= n; i++) 
		cin >> a[i], a[i] *= 1000,
		maxn = max(maxn, a[i]);
	cout << ef() << endl;

	return 0;
}