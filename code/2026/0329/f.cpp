#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e6+5;
int a[MAX], sorta[MAX], q[MAX];
signed main()
{
	int n, k; cin >> n >> k;
	for(int i = 1; i <= n; i++) 
	{
		int x; (void)scanf("%lld", &x);
		a[i] = sorta[i] = x;
	}
	sort(sorta + 1, sorta + n + 1);
	for(int i = 1; i <= n; i++) q[i] = q[i - 1] + sorta[i];
	for(int i = 1; i <= n; i++)
	{
		if(q[n] - a[i] < k) {
			printf("-1 ");
			continue;
		} else if(q[n] - a[i] == k) {
			printf("0 ");
			continue;
		}
		// 二分答案剩余班级的最大人数 x
		int l = 1, r = sorta[n];
		while(l < r)
		{
			int mid = (l + r) / 2;
			// 二分查找比 mid 大的
			int pos = upper_bound(sorta + 1, sorta + n + 1, mid) - sorta;
		    int cnt = n - pos + 1;
		    int sum = q[n] - q[pos - 1];

		    int need = sum - cnt * mid;
		    if(a[i] > mid) need = need - (a[i] - mid);

		    if(need <= k) r = mid;
		    else l = mid + 1;
		}
		printf("%lld ", l);
	}

	return 0;
}