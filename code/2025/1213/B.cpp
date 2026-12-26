#include<bits/stdc++.h>
using namespace std;

int a[105][105];
int main()
{
	int n; cin >> n;
	int r=0, c=(n-1)/2;
	a[r][c] = 1;

	for(int i=2; i <= n*n; i++)
	{
		if(!a[(r - 1 + n) % n][(c + 1) % n]) 
			r = (r - 1 + n) % n,
			c = (c + 1) % n,
			a[r][c] = i;
		else 
			r = (r + 1) % n,
			a[r][c] = i;
	}

	for(int i=0; i<n; i++)
	{
		for(int j=0; j<n; j++) cout << a[i][j] << ' ';
		cout << endl;
	}
	return 0;
}