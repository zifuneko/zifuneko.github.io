#include<bits/stdc++.h>
using namespace std;

const int MAX = 3e5 + 5;
struct Node { int id, num; } a[MAX];
int n, q; 
void solve()
{
	int k, b[10]; 
	cin >> k;
	for(int i = 1; i <= k; i++) cin >> b[i];
	for(int i = 1; i <= n; i++)
	{
		int flag = 0;
		for(int j = 1; j <= k; j++)
			if(a[i].id == b[j]) { flag = 1; break; }
		if(flag == 0) { cout << a[i].num << endl; break; }
	}
}

bool cmp(Node a, Node b) { return a.num < b.num; }
signed main()
{
	cin >> n >> q;
	for(int i = 1; i <= n; i++) cin >> a[i].num, a[i].id = i;
	sort(a + 1, a + n + 1, cmp);
	while(q--) solve();

	return 0;
}

