#include<bits/stdc++.h>
using namespace std;

int a[10][100];
int ans[10];
int main()
{
	int h, w, n;
	cin >> h >> w >> n;
	for(int i=1; i<=h; i++)
		for(int j=1; j<=w; j++)
			{ int x; cin >> x; a[i][x]++; }
	int mx = 0;
	while(n--)
	{
		int x; cin >> x;
		for(int i=1; i<=h; i++)
			ans[i] += a[i][x],
			mx = max(mx, ans[i]);
	}
	cout << mx;
	return 0;
}