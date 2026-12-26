

#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e3 + 5;
int mp[MAX][MAX];
int h[MAX], l[MAX], r[MAX];

int main()
{
	int n, t;
	cin >> n >> t;
	while(t--)
	{
		int x, y;
		cin >> x >> y;
		mp[x][y] = 1;
	}

	for(int i = 1; i <= n; i++) l[i] = 1, r[i] = n;

	int ans = 0;
	for(int i = 1; i <= n; i ++)
	{
		for(int j = 1; j <= n; j++)
			if(mp[i][j] == 0) h[j] = h[j] + 1;
			else h[j] = 0;
				
		int curL = 1;
		for(int j = 1; j <= n; j++)
			if(mp[i][j] == 0) l[j] = max(l[j], curL);
			else curL = j + 1, l[j] = 0;

		int curR = n;
		for(int j = n; j >= 1; j--)
			if(mp[i][j] == 0) r[j] = min(r[j], curR);
			else curR = j - 1, r[j] = n;		

		for(int j = 1; j <= n; j++)
			if(mp[i][j] == 0)
				ans = max(ans, min(h[j], (r[j] - l[j] + 1)));
	}
	cout << ans;

	return 0;

}