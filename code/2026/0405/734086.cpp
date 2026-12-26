#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e6 + 5;
const int MOD = 998244353;
int a[MAX], b[MAX];
int power[MAX];
int A = 0;

int qpow(int p)
{
	int res = 1;
	for(int i = 1; i <= p; i++, res *= 2, res %= MOD);
	return res;
}

signed main()
{
	cin.tie(nullptr)->ios::sync_with_stdio(false);
	int n, m;
	cin >> n >> m;
	for(int i = 0; i < n; i++)
	{
		char c; cin >> c;
		a[i] = c - '0';
	}
	for(int i = 0; i < n; i++)
	{
		char c; cin >> c;
		b[i] = c - '0';
	}
	reverse(a, a + n);
	reverse(b, b + n);
	for(int i = 0, p = 1; i < n; i++, p *= 2, p %= MOD)
	{
		A += a[i] * p;
		A %= MOD;
		A += b[i] * p;
		A %= MOD;
		power[i] = p;
	}
	while(m--)
	{
		int t, p;
		cin >> t >> p;
		if(t == 1)
		{
			if(a[p] == 0) a[p] = !a[p], A += power[p], A %= MOD;
			else a[p] = !a[p], A = A + MOD - power[p], A %= MOD;
		}
		if(t == 2)
		{
			if(b[p] == 0) b[p] = !b[p], A += power[p], A %= MOD;
			else b[p] = !b[p], A = A + MOD - power[p], A %= MOD;
		}
		cout << A << endl;
	}

	return 0;
}