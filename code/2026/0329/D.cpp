#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e6+5;
int a[MAX], sorta[MAX], q[MAX];
signed main()
{
	cin.tie(nullptr)->ios::sync_with_stdio(false);
	int n, k; cin >> n >> k;
	for(int i = 1; i <= n; i++) cin >> a[i], sorta[i] = a[i];
	sort(sorta + 1, sorta + n + 1);
	for(int i = 1; i <= n; i++) q[i] = q[i - 1] + sorta[i];
	for(int i = 1; i <= n; i++)
	{
		if(q[n] - a[i] < k) {
			cout << -1 << ' ';
			continue;
		} else if(q[n] - a[i] == k) {
			cout << 0 << ' ';
			continue;
		}
		// 二分答案剩余班级的最大人数 x
		int l = 0, r = sorta[n];
		while(l < r)
		{
			int mid = (l + r) / 2;
			// 二分查找比 mid 大的
			int pos = upper_bound(sorta + 1, sorta + n + 1, mid) - sorta;
			if(a[i] > mid) {
				if((q[n] - q[pos - 1] - a[i]) - (n - pos + 1 - 1) * mid <= k) r = mid;
				else l = mid + 1;
			} else {
				if((q[n] - q[pos - 1]) - (n - pos + 1) * mid <= k) r = mid;
				else l = mid + 1;
			}

		}
		cout << l << ' ';
	}

	return 0;
}