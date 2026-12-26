#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 19260817;

int qpow(int d, int p) {
	int res = 1;
	for(int x = d; p; p >>= 1, x = (x * x) % MOD)
		if(p & 1) res *= x, res %= MOD;
	return res;
}

signed main()
{
	string A, B;
	cin >> A >> B;

	int a = 0, b = 0;
	for(auto t : A) a = ((a * 10) + (t - '0')) % MOD;
	for(auto t : B) b = ((b * 10) + (t - '0')) % MOD;
	cout << a * qpow(b, MOD - 2) % MOD;

	return 0;
}