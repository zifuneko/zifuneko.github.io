#include<bits/stdc++.h>
// #define int long long
const int MOD = 26;
using namespace std;

int holes_cnt[26] = {1, 2, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0};
int a[(int)1e6+5];
signed main()
{
	string s; cin >> s;
	for(int i = 0; i < s.size(); i++)
		a[i] = s[i] - 'A';
	int ans = 0;
	for(int i = 0; i < 26; i++)
	{
		int sum = 0;
		for(int j = 0; j < s.size(); j++)
			sum += holes_cnt[(a[j] + i) % MOD];
		ans = max(ans, sum);
	}
	cout << ans;
	return 0;
}