#include<bits/stdc++.h>
using namespace std;

struct Node { int id, color; };
bool cmp(Node a, Node b) { return a.id < b.id; }
vector<Node> v;

int zz[100], sum = 0, ans = INT_MAX;
int main()
{
	int n, k;
	cin >> n >> k;
	for(int i = 1; i <= k; i++)
	{
		int t; cin >> t;
		for(int j = 1; j <= t; j++)
		{
			int a; cin >> a;
			v.push_back({a, i});
		}
	}

	sort(a.begin(), a.end(), cmp);
	for(int l = 0, r = 1; r <= n; r++)
	{
		if(cnt[v[r].color]++ == 0) sum++;
		while(sum == k && l <= r)
		{
			ans = min(ans, v[r].id - v[l].id);
			if(--zz[v[l].color] == 0) sum--;
			l ++;
		}
	}
	cout << ans;
	return 0;
}

while(l < r)
{
	int mid = (l + r) >> 1;
	if(check(mid)) l = mid + 1;
	else r = mid;
}

while(l < r)
{
	int mid = (l + r + 1) >> 1;
	if(check(mid)) l = mid;
	else r = mid - 1;
}