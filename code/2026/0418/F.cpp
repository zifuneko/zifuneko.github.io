#include<bits/stdc++.h>
using namespace std;

const int MAX = 2e5 + 5;
int a[MAX], p[MAX], c[MAX];
int main()
{
	int T; cin >> T;
	while(T--)
	{
		int n, M;
		cin >> n >> M;
		for(int i = 1; i <= n; i++) cin >> a[i];
		for(int i = 1; i <= n / 2; i++)
			p[i] = (a[n - i + 1] - a[i] + M) % M,
			c[i] = p[i] - p[i - 1];
		int po = 0, na = 0;
		for(int i = 1; i <= n / 2; i++)
			if(c[i] > 0) po += c[i];
			else na -= c[i];
		cout << max(po, na) << endl;
	}
	return 0;
}