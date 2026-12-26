#include<bits/stdc++.h>
using namespace std;

int main()
{
	int k, p; cin >> k >> p;
	string s; cin >> s;
	int mod = 1; for(int i = 1; i <= p; i++) mod *= 2;
	const int MOD = mod;

	int num = 0;
	for(int i = s.size() - 1, j = 1; i >= 0; i--, j = (j * 26) % MOD)
		num = (num + (s[i] - 'a') * j) % MOD;
	
	int len = s.size();
	while(k--)
	{
		int times = 1; for(int i = 1; i <= len; i++) times *= 26, times %= MOD;
		int x = num; for(int i = 1; i < x; i++) 
			num += num * times, num %= MOD;
		len = (len * num) % MOD;
	}
	cout << num;



	return 0;
}