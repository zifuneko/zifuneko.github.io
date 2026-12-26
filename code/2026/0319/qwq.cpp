#include<bits/stdc++.h>
using namespace std;

const int MAX = 5e3 + 5;
int a[MAX][MAX], q[MAX][MAX];
int query(int i1, int j1, int i2, int j2) {
	return q[i2][j2] - q[i1 - 1][j2] - q[i2][j1 - 1] + q[i1 - 1][j1 - 1];
}
int main()
{
	int n, m; cin >> n >> m;
	for(int i = 1; i <= n; i++)
	{
		int x, y, v;
		cin >> x >> y >> v;
		a[x + 1][y + 1] += v;
	}
	for(int i = 1; i <= MAX - 1; i++)
		for(int j = 1; j <= MAX - 1; j++)
			q[i][j] = q[i - 1][j] + q[i][j - 1] - q[i - 1][j - 1] + a[i][j];
	int ans = 0;
		for(int i = m; i <= MAX - 1; i++)
			for(int j = m; j <= MAX - 1; j++)
				ans = max(ans, query(i - m + 1, j - m + 1, i, j));
	cout << ans;
	return 0;
}
