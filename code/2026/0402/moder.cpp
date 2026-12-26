#include<bits/stdc++.h>
using namespace std;
const int MAX = 5e6 + 5;
const int MOD = 998244353;

int a[MAX], f[MAX][2][3];
// 0 aa 1 Aa 2 AA
int x[3][3][3] = {
	{ {1, 0, 0}, {2, 2, 0}, {0, 1, 0} }, 
	{ {2, 2, 0}, {4, 2, 4}, {0, 2, 2} }, 
	{ {0, 1, 0}, {0, 2, 2}, {0, 0, 1} }, 
};

int qpow(int d, int p) {
	int res = 1;
	for(int x = d; p; p >>= 1, x = (x * x) % MOD)
		if(p & 1) res *= x, res %= MOD;
	return res;
}
int inv(int n) { return qpow(n, MOD - 2); }

signed main()
{
	int n; cin >> n;
	for(int i = 0; i <= n; i++) cin >> a[i];
	for(int i = 1; i <= n; i++)
	{
		for(int j = 0; j < 3; j++) f[i][0][j] = (f[i - 1][0][j] + f[i - 1][1][j]) % MOD;
		for(int j = 0; j < 3; j++) f[i][1][j] = (f[i][0][j] * inv(x[a[i]][j][j]) + inv(x[a[0]][a[i]][j])) % MOD;
	}

	cout << (f[n][1][1] + f[n][1][2] + f[n][0][1] + f[n][0][2]) * inv(qpow(2, n) - 1);

	return 0;
}